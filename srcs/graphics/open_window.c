/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   open_window.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rnakatan <rnakatan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/09 18:59:00 by rnakatan          #+#    #+#             */
/*   Updated: 2026/12/26 11:20:38 by rnakatan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "graphics_internal.h"

static int	create_window(t_game *game)
{
	game->win = NULL;
	game->mlx = mlx_init();
	if (!game->mlx)
		return (put_error(ERR_MLX_INIT), 1);
	game->win = mlx_new_window(game->mlx, game->map.width * TILE_SIZE,
			game->map.height * TILE_SIZE, WINDOW_TITLE);
	if (!game->win)
		return (put_error(ERR_CREATE_WINDOW), 1);
	return (0);
}

int	open_window(t_game *game)
{
	ft_memset(game->images, 0, sizeof(game->images));
	if (create_window(game) || load_images(game->mlx, game->images))
		return (free_game(game), 1);
	return (0);
}
