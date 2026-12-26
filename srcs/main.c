/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rnakatan <rnakatan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/21 07:16:46 by rnakatan          #+#    #+#             */
/*   Updated: 2026/12/26 11:41:17 by rnakatan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "games.h"

int	main(int argc, char **argv)
{
	t_game	game;
	char	**body;

	if (parse_args(argc, argv))
		return (EXIT_FAILURE);
	body = parse_map(argv[1]);
	if (!body)
		return (EXIT_FAILURE);
	game.map = get_map(body);
	if (open_window(&game))
		return (EXIT_FAILURE);
	setup_game(&game);
	set_hooks(&game);
	run_game(&game);
	return (EXIT_SUCCESS);
}
