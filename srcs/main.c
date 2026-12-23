/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rivandri <rivandri@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 10:04:37 by rivandri          #+#    #+#             */
/*   Updated: 2026/12/23 19:56:27 by rivandri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	main(int argc, char **argv)
{
	t_shared	s;

	memset(&s, 0, sizeof(s));
	if (parse_args(argc, argv, &s) != 0)
		return (1);
	if (init_shared(&s) != 0)
	{
		cleanup_shared(&s);
		return (1);
	}
	if (start_simulation(&s) != 0)
	{
		cleanup_shared(&s);
		return (1);
	}
	join_all(&s);
	cleanup_shared(&s);
	return (0);
}
