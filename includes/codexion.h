/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: christophe26 <rivandri@student.42antanana  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 20:32:06 by christophe26      #+#    #+#             */
/*   Updated: 2026/12/08 20:32:27 by christophe26     ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <stdlib.h>
# include <stdio.h>
# include <string.h>

# define SCHED_FIFO 0
# define SCHED_EDF 1

typedef struct s_shared
{
	int	n;
	int	time_to_burnout;
	int	time_to_compile;
	int	time_to_debug;
	int	time_to_refactor;
	int	compiles_required;
	int	dongle_cooldown;
	int	scheduler;
}	t_shared;

int		parse_args(int ac, char **argv, t_shared *s);
int		ft_atoi_strict(const char *str, int *out);
int		parse_scheduler(const char *str);
void	print_usage(void);

#endif
