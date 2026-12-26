/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_map.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rnakatan <rnakatan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/19 20:47:07 by rnakatan          #+#    #+#             */
/*   Updated: 2026/12/26 11:17:27 by rnakatan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "games.h"

void	draw_image(t_game *game, t_position pos, void *image)
{
	mlx_put_image_to_window(game->mlx, game->win, image, pos.x * TILE_SIZE,
		pos.y * TILE_SIZE);
}

static void	*get_tile_image(t_assets *assets, char tile)
{
	if (tile == WALL)
		return (assets->wall);
	if (tile == PLAYER)
		return (assets->player);
	if (tile == GOAL)
		return (assets->goal);
	if (tile == COLLECTIBLE)
		return (assets->collectible);
	return (assets->floor);
}

void	draw_map(t_game *game)
{
	t_position	pos;

	pos.y = 0;
	while (pos.y < game->map.height)
	{
		pos.x = 0;
		while (pos.x < game->map.width)
		{
			draw_image(game, pos, get_tile_image(&game->map.assets,
					game->map.body[pos.y][pos.x]));
			pos.x++;
		}
		pos.y++;
	}
}
