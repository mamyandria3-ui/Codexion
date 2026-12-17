/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rivandri <rivandri@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 10:07:07 by rivandri          #+#    #+#             */
/*   Updated: 2026/12/17 10:07:17 by rivandri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	heap_swap(t_request *a, t_request *b)
{
	t_request	tmp;

	tmp = *a;
	*a = *b;
	*b = tmp;
}

static void	sift_up(t_shared *s, t_heap *h, int i)
{
	int	parent;

	while (i > 0)
	{
		parent = (i - 1) / 2;
		if (req_priority(s, &h->data[i], &h->data[parent]) >= 0)
			break ;
		heap_swap(&h->data[i], &h->data[parent]);
		i = parent;
	}
}

static void	sift_down(t_shared *s, t_heap *h, int i)
{
	int	left;
	int	right;
	int	best;

	while (1)
	{
		left = 2 * i + 1;
		right = 2 * i + 2;
		best = i;
		if (left < h->size
			&& req_priority(s, &h->data[left], &h->data[best]) < 0)
			best = left;
		if (right < h->size
			&& req_priority(s, &h->data[right], &h->data[best]) < 0)
			best = right;
		if (best == i)
			break ;
		heap_swap(&h->data[i], &h->data[best]);
		i = best;
	}
}

void	heap_push(t_shared *s, t_heap *h, t_request req)
{
	if (h->size >= h->capacity)
		return ;
	h->data[h->size] = req;
	h->size++;
	sift_up(s, h, h->size - 1);
}

t_request	heap_pop(t_shared *s, t_heap *h)
{
	t_request	res;

	res = h->data[0];
	h->size--;
	if (h->size > 0)
	{
		h->data[0] = h->data[h->size];
		sift_down(s, h, 0);
	}
	return (res);
}
