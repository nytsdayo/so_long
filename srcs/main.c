/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rnakatan <rnakatan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/21 07:16:46 by rnakatan          #+#    #+#             */
/*   Updated: 2026/12/26 11:17:27 by rnakatan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "games.h"

int	main(int argc, char **argv)
{
	t_game	game;

	init_game(&game);
	if (check_args(argc, argv) || load_map(&game.map, argv[1])
		|| init_graphics(&game))
		return (exit_game(&game), 1);
	init_player(&game);
	run_game(&game);
	return (0);
}
