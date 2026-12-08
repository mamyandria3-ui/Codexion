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
	int	v;

	v = 0;
	if (ft_atoi_strict("42", &v) == 0 && v == 42)
		printf("%s", "OK 42\n");
	if (ft_atoi_strict("-1", &v) == -1)
		printf("%s", "OK -1 rejeter\n");
	if (ft_atoi_strict("1a", &v) == -1)
		printf("%s", "OK 1a rejeter\n");
	if (ft_atoi_strict(NULL, &v) == -1)
		printf("%s", "OK NULL rejeter\n");
	if (ft_atoi_strict("", &v) == -1)
		printf("%s", "OK vide rejeter\n");
	if (ft_atoi_strict("+1", &v) == -1)
		printf("%s", "OK +1 rejeter\n");
	(void)argv;
	if (argc == 9)
		printf("%s\n", "On peut continuer");
	else
	{
		printf("%s\n", "Pas le bon nombre d'arguments");
		return (1);
	}
	return (0);
}
