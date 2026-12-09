/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: christophe26 <rivandri@student.42antanana  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 20:42:54 by christophe26      #+#    #+#             */
/*   Updated: 2026/12/08 20:43:56 by christophe26     ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	print_usage(void)
{
	fprintf(stderr,
		"Usage ./codexion <n coder> <burnout> <compile> <debug> "
		"<refactor> <compiles_required> <cooldown> <fifo|edf>\n");
}

static int	fill_shared(char **av, t_shared *s)
{
	int	*fields[7];
	int	i;

	fields[0] = &s->n;
	fields[1] = &s->time_to_burnout;
	fields[2] = &s->time_to_compile;
	fields[3] = &s->time_to_debug;
	fields[4] = &s->time_to_refactor;
	fields[5] = &s->compiles_required;
	fields[6] = &s->dongle_cooldown;
	i = 0;
	while (i < 7)
	{
		if (ft_atoi_strict(av[i + 1], fields[i]) != 0)
			return (-1);
		i++;
	}
	return (0);
}

static int	validate_args(t_shared *s)
{
	if (s->n <= 0)
		return (-1);
	if (s->time_to_burnout <= 0)
		return (-1);
	if (s->time_to_compile <= 0)
		return (-1);
	if (s->time_to_debug <= 0)
		return (-1);
	if (s->time_to_refactor <= 0)
		return (-1);
	if (s->compiles_required <= 0)
		return (-1);
	if (s->dongle_cooldown < 0)
		return (-1);
	if (s->scheduler == -1)
		return (-1);
	return (0);
}

int	parse_args(int ac, char **av, t_shared *s)
{
	if (ac != 9)
	{
		print_usage();
		return (-1);
	}
	if (fill_shared(av, s) != 0)
	{
		print_usage();
		return (-1);
	}
	s->scheduler = parse_scheduler(av[8]);
	if (validate_args(s) != 0)
	{
		print_usage();
		return (-1);
	}
	return (0);
}
