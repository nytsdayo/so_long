/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   struct.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rnakatan <rnakatan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/21 02:25:06 by rnakatan          #+#    #+#             */
/*   Updated: 2024/08/21 02:25:19 by rnakatan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef STRUCT_H
# define STRUCT_H

typedef struct s_position
{
	int			x;
	int			y;
}				t_position;

typedef enum e_image
{
	IMG_WALL,
	IMG_FLOOR,
	IMG_PLAYER,
	IMG_GOAL,
	IMG_COLLECTIBLE,
	IMG_COUNT
}				t_image;

typedef struct s_map
{
	char		**body;
	int			width;
	int			height;
}				t_map;

typedef struct s_player
{
	t_position	point;
	int			cnt_collectibles;
	int			cnt_moves;
}				t_player;

typedef struct s_game
{
	void		*mlx;
	void		*win;
	void		*images[IMG_COUNT];
	t_map		map;
	t_player	player;
}				t_game;

#endif
