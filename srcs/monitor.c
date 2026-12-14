/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: christophe26 <rivandri@student.42antanana  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 19:39:45 by christophe26      #+#    #+#             */
/*   Updated: 2026/12/14 20:53:47 by christophe26     ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	check_burnouts(t_shared *s)
{
	long	now;
	int		burned_id;
	int		i;

	now = get_time_ms();
	burned_id = 0;
	pthread_mutex_lock(&s->state_mutex);
	i = 0;
	while (i < s->n)
	{
		if (s->coders[i].compiles_done < s->compiles_required
			&& now >= s->coders[i].last_compile_start + s->time_to_burnout)
		{
			burned_id = s->coders[i].id;
			break ;
		}
		i++;
	}
	pthread_mutex_unlock(&s->state_mutex);
	if (burned_id > 0)
	{
		log_burnout(s, burned_id);
		return (1);
	}
	return (0);
}

static int	all_compiles_done(t_shared *s)
{
	int	result;
	int	i;

	result = 1;
	i = 0;
	pthread_mutex_lock(&s->state_mutex);
	while (i < s->n)
	{
		if (s->coders[i].compiles_done < s->compiles_required)
		{
			result = 0;
			break ;
		}
		i++;
	}
	pthread_mutex_unlock(&s->state_mutex);
	return (result);
}

static void	broadcast_all(t_shared *s)
{
	int	i;

	i = 0;
	while (i < s->n)
	{
		pthread_mutex_lock(&s->dongles[i].mutex);
		pthread_cond_broadcast(&s->dongles[i].cond);
		pthread_mutex_unlock(&s->dongles[i].mutex);
		i++;
	}
}

void	*monitor_routine(void *arg)
{
	t_shared	*s;

	s = (t_shared *)arg;
	while (!is_stop(s))
	{
		usleep(500);
		if (check_burnouts(s))
		{
			set_stop(s);
			broadcast_all(s);
			return (NULL);
		}
		if (all_compiles_done(s))
		{
			set_stop(s);
			broadcast_all(s);
			return (NULL);
		}
	}
	return (NULL);
}
