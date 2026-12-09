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
		return (-1);
	printf("n=%d\n", s.n);
	printf("burnout=%d\n", s.time_to_burnout);
	printf("compile=%d\n", s.time_to_compile);
	printf("debug=%d\n", s.time_to_debug);
	printf("refactor=%d\n", s.time_to_refactor);
	printf("compiles=%d\n", s.compiles_required);
	printf("cooldown=%d\n", s.dongle_cooldown);
	printf("sched=%d\n", s.scheduler);
	return (0);
}
