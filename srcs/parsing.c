/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rivandri <rivandri@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 10:09:02 by rivandri          #+#    #+#             */
/*   Updated: 2026/12/19 22:32:50 by rivandri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	print_usage(void)
{
	fprintf(stderr,
		"Usage ./codexion <n coder> <burnout> <compile> <debug> "
		"<refactor> <compiles_required> <cooldown> <fifo|edf>\n");
}

static int	parse_err(const char *name, const char *val)
{
	fprintf(stderr, "Error: invalid %s: %s\n", name, val);
	return (-1);
}

static int	fill_shared(char **av, t_shared *s)
{
	if (ft_atoi_strict(av[1], &s->n) != 0)
		return (parse_err("number_of_coders", av[1]));
	if (ft_atoi_strict(av[2], &s->time_to_burnout) != 0)
		return (parse_err("time_to_burnout", av[2]));
	if (ft_atoi_strict(av[3], &s->time_to_compile) != 0)
		return (parse_err("time_to_compile", av[3]));
	if (ft_atoi_strict(av[4], &s->time_to_debug) != 0)
		return (parse_err("time_to_debug", av[4]));
	if (ft_atoi_strict(av[5], &s->time_to_refactor) != 0)
		return (parse_err("time_to_refactor", av[5]));
	if (ft_atoi_strict(av[6], &s->compiles_required) != 0)
		return (parse_err("compiles_required", av[6]));
	if (ft_atoi_strict(av[7], &s->dongle_cooldown) != 0)
		return (parse_err("dongle_cooldown", av[7]));
	return (0);
}

static int	validate_args(t_shared *s, char **av)
{
	if (s->n <= 0 || s->n > 300)
		return (parse_err("number_of_coders", av[1]));
	if (s->time_to_burnout < 0)
		return (parse_err("time_to_burnout", av[2]));
	if (s->time_to_compile < 0)
		return (parse_err("time_to_compile", av[3]));
	if (s->time_to_debug < 0)
		return (parse_err("time_to_debug", av[4]));
	if (s->time_to_refactor < 0)
		return (parse_err("time_to_refactor", av[5]));
	if (s->compiles_required < 0)
		return (parse_err("compiles_required", av[6]));
	if (s->dongle_cooldown < 0)
		return (parse_err("dongle_cooldown", av[7]));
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
		return (-1);
	if (validate_args(s, av) != 0)
		return (-1);
	s->scheduler = parse_scheduler(av[8]);
	if (s->scheduler == -1)
		return (-1);
	return (0);
}
