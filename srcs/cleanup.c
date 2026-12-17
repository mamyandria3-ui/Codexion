/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rivandri <rivandri@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 10:05:26 by rivandri          #+#    #+#             */
/*   Updated: 2026/12/17 10:05:33 by rivandri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	cleanup_shared(t_shared *s)
{
	int	i;

	if (s-> dongles)
	{
		i = 0;
		while (i < s->n)
		{
			if (s->dongles[i].queue.data != NULL)
			{
				pthread_mutex_destroy(&s->dongles[i].mutex);
				pthread_cond_destroy(&s->dongles[i].cond);
				heap_free(&s->dongles[i].queue);
			}
			i++;
		}
		free(s->dongles);
		s->dongles = NULL;
	}
	pthread_mutex_destroy(&s->state_mutex);
	pthread_mutex_destroy(&s->log_mutex);
	if (s->coders)
	{
		free(s->coders);
		s->coders = NULL;
	}
}
