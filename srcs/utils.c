/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rivandri <rivandri@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 10:10:03 by rivandri          #+#    #+#             */
/*   Updated: 2026/12/17 10:10:52 by rivandri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	ft_is_digit(char c)
{
	if (c >= '0' && c <= '9')
		return (1);
	else
		return (0);
}

int	ft_atoi_strict(const char *str, int *out)
{
	int	i;
	int	res;

	i = 0;
	res = 0;
	if (!out)
		return (-1);
	if (!str)
		return (-1);
	if (str[i] == '\0')
		return (-1);
	if (str[i] == '-' || str[i] == '+')
		return (-1);
	while (str[i] != '\0')
	{
		if (ft_is_digit(str[i]) == 0)
			return (-1);
		if (res > (2147483647 - (str[i] - '0')) / 10)
			return (-1);
		res = res * 10 + (str[i] - '0');
		i++;
	}
	*out = res;
	return (0);
}

int	parse_scheduler(const char *str)
{
	if (!str)
		return (-1);
	if (strcmp(str, "fifo") == 0)
		return (CODEXION_FIFO);
	if (strcmp(str, "edf") == 0)
		return (CODEXION_EDF);
	fprintf(stderr, "Error: scheduler must be fifo or edf\n");
	return (-1);
}

int	is_stop(t_shared *s)
{
	int	val;

	pthread_mutex_lock(&s->state_mutex);
	val = s->stop;
	pthread_mutex_unlock(&s->state_mutex);
	return (val);
}

void	set_stop(t_shared *s)
{
	pthread_mutex_lock(&s->state_mutex);
	s->stop = 1;
	pthread_mutex_unlock(&s->state_mutex);
}
