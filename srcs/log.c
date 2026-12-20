/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   log.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rivandri <rivandri@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 10:08:22 by rivandri          #+#    #+#             */
/*   Updated: 2026/12/19 15:37:29 by rivandri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	log_take(t_shared *s, int id)
{
	pthread_mutex_lock(&s->log_mutex);
	if (!is_stop(s))
		printf("%ld %d has taken a dongle\n", elapsed_ms(s), id);
	pthread_mutex_unlock(&s->log_mutex);
}

void	log_compiling(t_shared *s, int id)
{
	pthread_mutex_lock(&s->log_mutex);
	if (!is_stop(s))
		printf("%ld %d is compiling\n", elapsed_ms(s), id);
	pthread_mutex_unlock(&s->log_mutex);
}

void	log_debugging(t_shared *s, int id)
{
	pthread_mutex_lock(&s->log_mutex);
	if (!is_stop(s))
		printf("%ld %d is debugging\n", elapsed_ms(s), id);
	pthread_mutex_unlock(&s->log_mutex);
}

void	log_refactoring(t_shared *s, int id)
{
	pthread_mutex_lock(&s->log_mutex);
	if (!is_stop(s))
		printf("%ld %d is refactoring\n", elapsed_ms(s), id);
	pthread_mutex_unlock(&s->log_mutex);
}

void	log_burnout(t_shared *s, int id)
{
	pthread_mutex_lock(&s->log_mutex);
	printf("%ld %d burned out\n", elapsed_ms(s), id);
	pthread_mutex_unlock(&s->log_mutex);
}
