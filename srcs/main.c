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
	t_shared	s2;
	t_request	a = {1, 0, 500};
	t_request	b = {2, 1, 100};

	s2.scheduler = CODEXION_FIFO;
	
	if (req_priority(&s2, &a, &b) < 0)
		fprintf(stderr, "OK fifo a avant b\n");
	if (req_priority(&s2, &b, &a) > 0)
		fprintf(stderr, "OK fifo b apres a\n");

	s2.scheduler = CODEXION_EDF;

	if (req_priority(&s2, &a, &b) > 0)
		fprintf(stderr, "OK edf b avant a\n");
	if (req_priority(&s, &a, &b) < 0)
		fprintf(stderr, "OK edf b prioritaire\n");

	printf("init OK: n = %d\n", s.n);
	printf("coders[0].id=%d\n", s.coders[0].id);
	printf("dongles[0].available=%d\n", s.dongles[0].available);
	cleanup_shared(&s);
	return (0);
}
