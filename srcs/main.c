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
	printf("%s", "Test atoi\n");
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
	printf("%s", "Test scheduler\n");
	if (parse_scheduler("fifo") == SCHED_FIFO)
		printf("%s", "OK fifo\n");
	if (parse_scheduler("edf") == SCHED_EDF)
		printf("%s", "OK edf\n");
	if (parse_scheduler("NULL") == -1)
		printf("%s", "OK null rejeter\n");
	if (parse_scheduler("") == -1)
		printf("%s", "OK vide rejeter\n");
	if (parse_scheduler("fif") == -1)
		printf("%s", "OK fif rejeter\n");
	if (parse_scheduler("fifo ") == -1)
		printf("%s", "OK fifo_ rejeter\n");
	if (parse_scheduler("edf2") == -1)
		printf("%s", "OK edf1 rejeter\n");
	if (parse_scheduler("FIFO") == -1)
		printf("%s", "OK FIFO rejeter\n");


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
