/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   graphics_internal.h                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rnakatan <rnakatan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 11:34:56 by rnakatan          #+#    #+#             */
/*   Updated: 2026/12/26 11:34:56 by rnakatan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GRAPHICS_INTERNAL_H
# define GRAPHICS_INTERNAL_H
# include "games.h"
# include "mlx.h"
# define TILE_SIZE 128
# define WINDOW_TITLE "so_long"
# define WALL_PATH "./assets/wall/wall.xpm"
# define FLOOR_PATH "./assets/floor/floor.xpm"
# define PLAYER_PATH "./assets/players/player.xpm"
# define GOAL_PATH "./assets/goal/goal.xpm"
# define COLLECTIBLE_PATH "./assets/collect/collect.xpm"
# define ERR_MLX_INIT "Error\nFailed to initialize mlx\n"
# define ERR_CREATE_WINDOW "Error\nFailed to create window\n"
# define ERR_SET_WALL "Error\nFailed to set wall image\n"
# define ERR_SET_FLOOR "Error\nFailed to set floor image\n"
# define ERR_SET_PLAYER "Error\nFailed to set player image\n"
# define ERR_SET_GOAL "Error\nFailed to set goal image\n"
# define ERR_SET_COLLECT "Error\nFailed to set collectible image\n"

int		load_images(void *mlx, void **images);

#endif
