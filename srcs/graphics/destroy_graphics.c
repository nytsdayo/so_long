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

#include "graphics_internal.h"

static void	destroy_images(void *mlx, void **images)
{
	int	i;

	i = 0;
	while (i < IMG_COUNT)
	{
		if (images[i])
			mlx_destroy_image(mlx, images[i]);
		i++;
	}
}

void	destroy_graphics(t_game *game)
{
	if (!game->mlx)
		return ;
	destroy_images(game->mlx, game->images);
	if (game->win)
		mlx_destroy_window(game->mlx, game->win);
	mlx_destroy_display(game->mlx);
	free(game->mlx);
}
