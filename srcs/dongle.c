/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rivandri <rivandri@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 10:03:19 by rivandri          #+#    #+#             */
/*   Updated: 2026/12/13 17:54:17 by rivandri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	can_take_dongle(t_dongle *d, int coder_id)
{
	if (heap_empty(&d->queue))
		return (0);
	if (heap_peek(&d->queue)->coder_id != coder_id)
		return (0);
	if (d->available == 0)
		return (0);
	if (get_time_ms() < d->cooldown_until)
		return (0);
	return (1);
}

static int	wait_dongle(t_shared *s, t_dongle *d, int coder_id)
{
	long			target;
	struct timespec	ts;

	while (!is_stop(s) && !can_take_dongle(d, coder_id))
	{
		target = compute_wait(d, coder_id);
		ts = ms_to_timespec(target);
		pthread_cond_timedwait(&d->cond, &d->mutex, &ts);
	}
	if (is_stop(s))
		return (-1);
	return (0);
}

void	release_dongle(t_shared *s, int idx)
{
	t_dongle	*d;

	d = &s->dongles[idx];
	pthread_mutex_lock(&d->mutex);
	d->available = 1;
	d->cooldown_until = get_time_ms() + s->dongle_cooldown;
	pthread_cond_broadcast(&d->cond);
	pthread_mutex_unlock(&d->mutex);
}

int	take_dongle(t_shared *s, t_coder *c, int idx)
{
	t_request		req;
	t_dongle		*d;

	d = &s->dongles[idx];
	req.coder_id = c->id;
	req.deadline = coder_deadline(s, c);
	pthread_mutex_lock(&d->mutex);
	req.arrival_seq = d->arrival_counter++;
	heap_push(s, &d->queue, req);
	if (wait_dongle(s, d, req.coder_id) != 0)
	{
		pthread_mutex_unlock(&d->mutex);
		return (-1);
	}
	heap_pop(s, &d->queue);
	d->available = 0;
	pthread_mutex_unlock(&d->mutex);
	log_take(s, c->id);
	return (0);
}

int	take_two_dongles(t_shared *s, t_coder *c)
{
	int	first;
	int	second;
	int	tmp;

	if (s->n == 1)
		return (take_dongle(s, c, 0));
	first = c->id - 1;
	second = c->id % s->n;
	if (first > second)
	{
		tmp = first;
		first = second;
		second = tmp;
	}
	if (take_dongle(s, c, first) != 0)
		return (-1);
	if (take_dongle(s, c, second) != 0)
	{
		release_dongle(s, first);
		return (-1);
	}
	return (0);
}
