/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   create_map.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rnakatan <rnakatan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/09 18:59:00 by rnakatan          #+#    #+#             */
/*   Updated: 2024/08/19 07:30:18 by rnakatan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "games.h"

int		set_images(t_game *game);
void	draw_map(t_game *game, t_assets assets);

int	create_map(t_game *game)
{
	game->map.width = ft_cnt_col(game->map.body);
	game->map.height = ft_cnt_row(game->map.body);
	game->win = mlx_new_window(game->mlx, game->map.width * TILE_SIZE,
			game->map.height * TILE_SIZE, "so_long");
	if (!game->win)
		return (put_error(ERR_CREATE_WINDOW), 1);
	if (set_images(game))
		return (1);
	draw_map(game, game->map.assets);
	return (0);
}

int	set_images(t_game *game)
{
	t_position	ptrs;

	game->map.assets.wall = set_image(game, WALL_PATH, &ptrs);
	if (!game->map.assets.wall)
		return (put_error(ERR_SET_WALL), 1);
	game->map.assets.floor = set_image(game, FLOOR_PATH, &ptrs);
	if (!game->map.assets.floor)
		return (put_error(ERR_SET_FLOOR), 1);
	game->map.assets.player = set_image(game, PLAYER_PATH, &ptrs);
	if (!game->map.assets.player)
		return (put_error(ERR_SET_PLAYER), 1);
	game->map.assets.goal = set_image(game, GOAL_PATH, &ptrs);
	if (!game->map.assets.goal)
		return (put_error(ERR_SET_GOAL), 1);
	game->map.assets.collectible = set_image(game, COLLECTIBLE_PATH, &ptrs);
	if (!game->map.assets.collectible)
		return (put_error(ERR_SET_COLLECT), 1);
	return (0);
}

void	draw_map(t_game *game, t_assets assets)
{
	t_position	pos;
	char		c;

	pos.y = 0;
	while (pos.y < game->map.height)
	{
		pos.x = 0;
		while (pos.x < game->map.width)
		{
			c = game->map.body[pos.y][pos.x];
			if (c == WALL)
				draw_image(game, pos, assets.wall);
			else if (c == FLOOR)
				draw_image(game, pos, assets.floor);
			else if (c == PLAYER)
				draw_image(game, pos, assets.player);
			else if (c == GOAL)
				draw_image(game, pos, assets.goal);
			else if (c == COLLECTIBLE)
				draw_image(game, pos, assets.collectible);
			pos.x++;
		}
		pos.y++;
	}
}
