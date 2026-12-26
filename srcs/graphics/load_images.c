/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   load_images.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rnakatan <rnakatan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/19 20:47:07 by rnakatan          #+#    #+#             */
/*   Updated: 2026/12/26 11:17:27 by rnakatan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "games.h"

static void	*load_image(void *mlx, char *path)
{
	int	width;
	int	height;

	return (mlx_xpm_file_to_image(mlx, path, &width, &height));
}

int	load_images(void *mlx, t_assets *assets)
{
	assets->wall = load_image(mlx, WALL_PATH);
	if (!assets->wall)
		return (put_error(ERR_SET_WALL), 1);
	assets->floor = load_image(mlx, FLOOR_PATH);
	if (!assets->floor)
		return (put_error(ERR_SET_FLOOR), 1);
	assets->player = load_image(mlx, PLAYER_PATH);
	if (!assets->player)
		return (put_error(ERR_SET_PLAYER), 1);
	assets->goal = load_image(mlx, GOAL_PATH);
	if (!assets->goal)
		return (put_error(ERR_SET_GOAL), 1);
	assets->collectible = load_image(mlx, COLLECTIBLE_PATH);
	if (!assets->collectible)
		return (put_error(ERR_SET_COLLECT), 1);
	return (0);
}
