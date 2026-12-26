/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_map.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rnakatan <rnakatan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/19 20:47:07 by rnakatan          #+#    #+#             */
/*   Updated: 2026/12/26 11:29:55 by rnakatan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "graphics_internal.h"

static void	*get_tile_image(void **images, char tile)
{
	int	i;

	i = 0;
	while (i < IMG_COUNT)
	{
		if (TILES[i] == tile)
			return (images[i]);
		i++;
	}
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
