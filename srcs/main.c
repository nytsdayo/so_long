/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rnakatan <rnakatan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/21 07:16:46 by rnakatan          #+#    #+#             */
/*   Updated: 2026/03/05 10:33:19 by rnakatan         ###   ########.fr       */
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

static int	has_ber_extension(char *path)
{
	size_t	len;

	len = ft_strlen(path);
	if (len <= 4)
		return (0);
	return (ft_strnstr(&path[len - 4], ".ber", 4) != NULL);
}

int	main(int argc, char **argv)
{
	t_game	game;

	if (argc != 2)
		return (put_error(ERR_USAGE), 1);
	if (!has_ber_extension(argv[1]))
		return (put_error(ERR_EXTENSION), 1);
	init_game(&game);
	if (game.mlx == NULL)
		return (put_error(ERR_MLX_INIT), 1);
	game.map.body = read_map(argv[1]);
	if (!game.map.body)
		return (put_error(ERR_READ_MAP), exit_game(&game), 1);
	if (set_player(&game) || set_goal(&game) || set_collectibles(&game)
		|| is_invalid_map(&game, game.map.body) || create_map(&game))
		return (exit_game(&game), 1);
	set_hooks(&game);
	mlx_loop(game.mlx);
	return (0);
}
