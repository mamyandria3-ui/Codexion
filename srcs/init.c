/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rivandri <rivandri@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 10:08:11 by rivandri          #+#    #+#             */
/*   Updated: 2026/12/19 16:09:24 by rivandri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	init_dongles(t_shared *s)
{
	int	i;

	i = 0;
	while (i < s->n)
	{
		if (pthread_mutex_init(&s->dongles[i].mutex, NULL) != 0)
			return (-1);
		if (pthread_cond_init(&s->dongles[i].cond, NULL) != 0)
			return (-1);
		if (heap_init(&s->dongles[i].queue, s->n) != 0)
			return (-1);
		s->dongles[i].available = 1;
		s->dongles[i].cooldown_until = 0;
		s->dongles[i].arrival_counter = 0;
		i++;
	}
	return (0);
}

static void	init_coders(t_shared *s)
{
	int	i;

	i = 0;
	while (i < s->n)
	{
		s->coders[i].id = i + 1;
		s->coders[i].shared = s;
		s->coders[i].compiles_done = 0;
		s->coders[i].last_compile_start = s->start_ms;
		i++;
	}
}

int	init_shared(t_shared *s)
{
	s->coders = NULL;
	s->dongles = NULL;
	s->stop = 0;
	s->start_ms = get_time_ms();
	s->coders = malloc(s->n * sizeof(t_coder));
	if (!s->coders)
	{
		fprintf(stderr, "Failed allocation memory\n");
		return (-1);
	}
	s->dongles = malloc(s->n * sizeof(t_dongle));
	if (!s->dongles)
	{
		fprintf(stderr, "Failed allocation memory\n");
		return (-1);
	}
	if (pthread_mutex_init(&s->state_mutex, NULL) != 0)
		return (-1);
	if (pthread_mutex_init(&s->log_mutex, NULL) != 0)
		return (-1);
	memset(s->dongles, 0, s->n * sizeof(t_dongle));
	if (init_dongles(s) != 0)
		return (-1);
	init_coders(s);
	return (0);
}

int	start_simulation(t_shared *s)
{
	int	i;

	i = 0;
	s->start_ms = get_time_ms();
	while (i < s->n)
	{
		s->coders[i].last_compile_start = s->start_ms;
		i++;
	}
	i = 0;
	while (i < s->n)
	{
		if (pthread_create(&s->coders[i].thread, NULL,
				coder_routine, &s->coders[i]) != 0)
			return (-1);
		i++;
	}
	if (pthread_create(&s->monitor_thread, NULL,
			monitor_routine, s) != 0)
		return (-1);
	return (0);
}

void	join_all(t_shared *s)
{
	int	i;

	i = 0;
	while (i < s->n)
	{
		pthread_join(s->coders[i].thread, NULL);
		i++;
	}
	pthread_join(s->monitor_thread, NULL);
}
