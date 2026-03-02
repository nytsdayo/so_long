/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rnakatan <rnakatan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/21 07:16:46 by rnakatan          #+#    #+#             */
/*   Updated: 2025/08/26 21:14:29 by rnakatan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "games.h"

void	init_game(t_game *game)
{
	game->mlx = mlx_init();
	game->win = NULL;
	game->map.body = NULL;
	game->map.assets.wall = NULL;
	game->map.assets.floor = NULL;
	game->map.assets.player = NULL;
	game->map.assets.goal = NULL;
	game->map.assets.collectible = NULL;
}

int	main(int argc, char **argv)
{
	t_game	game;

	if (argc != 2)
		return (put_error("Error!\nCollect:./so_long <mappath>"), 1);
	if (!ft_strnstr(argv[1], ".ber", ft_strlen(argv[1])))
		return (put_error("Error!\nInvalid file extension\n"), 1);
	init_game(&game);
	if(game.mlx == NULL)
		return(1);
	game.map.body = read_map(argv[1]);
	if (!game.map.body)
		exit_error_game(&game, "Error\nFailed to read map\n");
	set_player(&game);
	set_goal(&game);
	if (is_invalid_map(&game, game.map.body))
		exit_error_game(&game, "Error!\nInvalid map\n");
	create_map(&game);
	set_hooks(&game);
	mlx_loop(game.mlx);
	return (0);
}
