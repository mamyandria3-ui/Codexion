/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rivandri <rivandri@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 10:06:42 by rivandri          #+#    #+#             */
/*   Updated: 2026/12/17 10:11:23 by rivandri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	heap_init(t_heap *h, int capacity)
{
	h->data = malloc(capacity * sizeof(t_request));
	if (!h->data)
		return (-1);
	h->size = 0;
	h->capacity = capacity;
	return (0);
}

void	heap_free(t_heap *h)
{
	if (h->data)
		free(h->data);
	h->data = NULL;
	h->size = 0;
	h->capacity = 0;
}

int	heap_empty(t_heap *h)
{
	return (h->size == 0);
}

t_request	*heap_peek(t_heap *h)
{
	if (h->size == 0)
		return (NULL);
	return (&h->data[0]);
}
