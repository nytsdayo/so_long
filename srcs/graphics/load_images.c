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

#include "graphics_internal.h"

int	load_images(void *mlx, void **images)
{
	static char	*paths[IMG_COUNT] = {WALL_PATH, FLOOR_PATH, PLAYER_PATH,
		GOAL_PATH, COLLECTIBLE_PATH};
	static char	*errors[IMG_COUNT] = {ERR_SET_WALL, ERR_SET_FLOOR,
		ERR_SET_PLAYER, ERR_SET_GOAL, ERR_SET_COLLECT};
	int			width;
	int			height;
	int			i;

	i = 0;
	while (i < IMG_COUNT)
	{
		images[i] = mlx_xpm_file_to_image(mlx, paths[i], &width, &height);
		if (!images[i])
			return (put_error(errors[i]), 1);
		i++;
	}
	return (0);
}
