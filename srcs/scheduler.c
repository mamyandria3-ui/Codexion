/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scheduler.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: christophe26 <rivandri@student.42antanana  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 18:51:51 by christophe26      #+#    #+#             */
/*   Updated: 2026/12/09 19:06:37 by christophe26     ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	fifo_cmp(t_request *a, t_request *b)
{
	if (a->arrival_seq < b->arrival_seq)
		return (-1);
	if (a->arrival_seq > b->arrival_seq)
		return (1);
	return (0);
}

static int	edf_cmp(t_request *a, t_request *b)
{
	if (a->deadline < b->deadline)
		return (-1);
	if (a->deadline > b->deadline)
		return (1);
	if (a->arrival_seq < b->arrival_seq)
		return (-1);
	if (a->arrival_seq > b->arrival_seq)
		return (1);
	if (a->coder_id < b->coder_id)
		return (-1);
	if (a->coder_id > b->coder_id)
		return (1);
	return (0);
}

long	coder_deadline(t_shared *s, t_coder *c)
{
	return (c->last_compile_start + s->time_to_burnout);
}

int	req_priority(t_shared *s, t_request *a, t_request *b)
{
	if (s->scheduler == CODEXION_FIFO)
		return (fifo_cmp(a, b));
	if (s->scheduler == CODEXION_EDF)
		return (edf_cmp(a, b));
	return (0);
}
