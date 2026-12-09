/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: christophe26 <rivandri@student.42antanana  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 20:39:06 by christophe26      #+#    #+#             */
/*   Updated: 2026/12/08 20:39:49 by christophe26     ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	main(int argc, char **argv)
{
	t_shared	s;

	if (parse_args(argc, argv, &s) != 0)
		return (1);
	if (init_shared(&s) != 0)
	{
		cleanup_shared(&s);
		return (1);
	}
	printf("init OK: n = %d\n", s.n);
	printf("coders[0].id=%d\n", s.coders[0].id);
	printf("dongles[0].available=%d\n", s.dongles[0].available);
	cleanup_shared(&s);
	return (0);
}
