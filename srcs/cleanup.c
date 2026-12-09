/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: christophe26 <rivandri@student.42antanana  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 16:31:53 by christophe26      #+#    #+#             */
/*   Updated: 2026/12/09 16:41:51 by christophe26     ###   ########.fr       */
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
