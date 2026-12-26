/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   destroy_graphics.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rnakatan <rnakatan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 11:17:27 by rnakatan          #+#    #+#             */
/*   Updated: 2026/12/26 11:17:27 by rnakatan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "games.h"

static void	destroy_images(void *mlx, t_assets *assets)
{
	if (assets->wall)
		mlx_destroy_image(mlx, assets->wall);
	if (assets->floor)
		mlx_destroy_image(mlx, assets->floor);
	if (assets->player)
		mlx_destroy_image(mlx, assets->player);
	if (assets->goal)
		mlx_destroy_image(mlx, assets->goal);
	if (assets->collectible)
		mlx_destroy_image(mlx, assets->collectible);
}

void	destroy_graphics(t_game *game)
{
	if (!game->mlx)
		return ;
	destroy_images(game->mlx, &game->map.assets);
	if (game->win)
		mlx_destroy_window(game->mlx, game->win);
	mlx_destroy_display(game->mlx);
	free(game->mlx);
}
