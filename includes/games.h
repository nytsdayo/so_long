/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   games.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rnakatan <rnakatan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/21 02:24:55 by rnakatan          #+#    #+#             */
/*   Updated: 2026/12/26 11:34:56 by rnakatan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GAMES_H
# define GAMES_H
# include "struct.h"
# include "utils.h"
# define WALL '1'
# define FLOOR '0'
# define PLAYER 'P'
# define GOAL 'E'
# define COLLECTIBLE 'C'
// same order as t_image
# define TILES "10PEC"

// parse/
int			parse_args(int argc, char **argv);
char		**parse_map(char *path);

// game/
void		setup_game(t_game *game);
void		set_hooks(t_game *game);
void		run_game(t_game *game);
void		free_game(t_game *game);
void		exit_game(t_game *game, int status);

// map/
t_map		get_map(char **body);
int			count_tile(char **map, char tile);
t_position	find_tile(char **map, char tile);
void		free_map(char **map);

// graphics/
int			open_window(t_game *game);
void		draw_map(t_game *game);
void		draw_image(t_game *game, t_position pos, void *image);
void		destroy_graphics(t_game *game);

// player/
void		move_player(t_game *game, int keycode);

#endif
