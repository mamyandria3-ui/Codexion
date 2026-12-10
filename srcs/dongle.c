/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: christophe26 <rivandri@student.42antanana  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 13:36:36 by christophe26      #+#    #+#             */
/*   Updated: 2026/12/09 13:40:47 by christophe26     ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	take_dongle(t_shared *s, t_coder *c, int idx)
{
	(void)s;
	(void)c;
	(void)idx;
	return (0);
}

int	take_two_dongles(t_shared *s, t_coder *c)
{
	(void)s;
	(void)c;
	return (0);
}

void	release_dongle(t_shared *s, int idx)
{
	t_dongle	*d;

	d = &s->dongles[idx];
	pthread_mutex_lock(&d->mutex);
	d->cooldown_until = get_time_ms() + s->dongle_cooldown;
	pthread_cond_broadcast(&d->cond);
	pthread_mutex_unlock(&d->mutex);
}
