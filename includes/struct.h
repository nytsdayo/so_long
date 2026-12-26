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

typedef struct s_assets
{
	void		*wall;
	void		*floor;
	void		*player;
	void		*goal;
	void		*collectible;
}				t_assets;

typedef struct s_map
{
	char		**body;
	int			width;
	int			height;
	t_assets	assets;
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
	t_map		map;
	t_player	player;
}				t_game;

#endif
