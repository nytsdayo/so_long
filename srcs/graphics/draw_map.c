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

static void	*get_tile_image(void **images, char tile)
{
	if (tile == WALL)
		return (images[IMG_WALL]);
	if (tile == PLAYER)
		return (images[IMG_PLAYER]);
	if (tile == GOAL)
		return (images[IMG_GOAL]);
	if (tile == COLLECTIBLE)
		return (images[IMG_COLLECTIBLE]);
	return (images[IMG_FLOOR]);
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
			draw_image(game, pos, get_tile_image(game->images,
					game->map.body[pos.y][pos.x]));
			pos.x++;
		}
		pos.y++;
	}
}
