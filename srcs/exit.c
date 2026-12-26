/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rnakatan <rnakatan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/10 02:15:09 by rnakatan          #+#    #+#             */
/*   Updated: 2024/08/19 06:16:33 by rnakatan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "games.h"

static void	destroy_images(void *mlx, t_assets assets)
{
	if (assets.wall)
		mlx_destroy_image(mlx, assets.wall);
	if (assets.floor)
		mlx_destroy_image(mlx, assets.floor);
	if (assets.player)
		mlx_destroy_image(mlx, assets.player);
	if (assets.goal)
		mlx_destroy_image(mlx, assets.goal);
	if (assets.collectible)
		mlx_destroy_image(mlx, assets.collectible);
}

void	exit_game(t_game *game)
{
	if (game->map.body)
		free_map(game->map.body);
	if (game->mlx)
	{
		destroy_images(game->mlx, game->map.assets);
		if (game->win)
			mlx_destroy_window(game->mlx, game->win);
		mlx_destroy_display(game->mlx);
		free(game->mlx);
	}
}

int	exit_success_game(t_game *game)
{
	write(1, "CLEAR!!!\n", 9);
	exit_game(game);
	exit(EXIT_SUCCESS);
}

int	exit_failure_game(t_game *game)
{
	write(1, "GAME OVER!!!\n", 13);
	exit_game(game);
	exit(EXIT_SUCCESS);
}

void	free_map(char **map)
{
	int	i;

	i = 0;
	while (map[i])
	{
		free(map[i]);
		i++;
	}
	free(map);
}
