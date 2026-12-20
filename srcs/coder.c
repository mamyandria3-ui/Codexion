/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rivandri <rivandri@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 10:05:46 by rivandri          #+#    #+#             */
/*   Updated: 2026/12/19 22:51:15 by rivandri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	coder_should_stop(t_shared *s, t_coder *c)
{
	int	result;

	pthread_mutex_lock(&s->state_mutex);
	if (s->stop)
		result = 1;
	else if (c->compiles_done >= s->compiles_required)
		result = 1;
	else
		result = 0;
	pthread_mutex_unlock(&s->state_mutex);
	return (result);
}

static void	release_two_dongles(t_shared*s, t_coder *c)
{
	int	first;
	int	second;
	int	tmp;

	if (s->n == 1)
	{
		release_dongle(s, 0);
		return ;
	}
	first = c->id - 1;
	second = c->id % s->n;
	if (first > second)
	{
		tmp = first;
		first = second;
		second = tmp;
	}
	release_dongle(s, first);
	release_dongle(s, second);
}

static int	do_compile(t_shared *s, t_coder *c)
{
	int	should_stop;

	should_stop = 0;
	if (take_two_dongles(s, c) != 0)
		return (-1);
	pthread_mutex_lock(&s->state_mutex);
	c->last_compile_start = get_time_ms();
	pthread_mutex_unlock(&s->state_mutex);
	log_compiling(s, c->id);
	sleep_ms(s, s->time_to_compile);
	release_two_dongles(s, c);
	pthread_mutex_lock(&s->state_mutex);
	c->compiles_done++;
	if (s->stop)
		should_stop = 1;
	else
		should_stop = c->compiles_done >= s->compiles_required;
	pthread_mutex_unlock(&s->state_mutex);
	if (should_stop)
		return (0);
	log_debugging(s, c->id);
	return (0);
}

void	*coder_routine(void *arg)
{
	t_coder		*c;
	t_shared	*s;

	c = (t_coder *)arg;
	s = c->shared;
	while (!coder_should_stop(s, c))
	{
		if (do_compile(s, c) != 0)
			break ;
		if (coder_should_stop(s, c))
			break ;
		sleep_ms(s, s->time_to_debug);
		if (coder_should_stop(s, c))
			break ;
		log_refactoring(s, c->id);
		sleep_ms(s, s->time_to_refactor);
	}
	return (NULL);
}
