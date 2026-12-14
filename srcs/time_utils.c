/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rivandri <rivandri@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 10:05:27 by rivandri          #+#    #+#             */
/*   Updated: 2026/12/13 17:48:57 by rivandri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

long	get_time_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000L + tv.tv_usec / 1000L);
}

struct timespec	ms_to_timespec(long ms)
{
	struct timespec	ts;

	ts.tv_sec = ms / 1000;
	ts.tv_nsec = (ms % 1000) * 1000000L;
	return (ts);
}

long	compute_wait(t_dongle *d, int coder_id)
{
	long	target;

	if ((heap_peek(&d->queue)->coder_id == coder_id)
		&& (get_time_ms() < d->cooldown_until))
		target = d->cooldown_until;
	else
		target = get_time_ms() + 5;
	return (target);
}

void	sleep_ms(t_shared *s, long ms)
{
	long	deadline;

	deadline = get_time_ms() + ms;
	while ((get_time_ms() < deadline) && !is_stop(s))
	{
		usleep(500);
	}
}

long	elapsed_ms(t_shared *s)
{
	return (get_time_ms() - s->start_ms);
}
