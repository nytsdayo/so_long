/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   games.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rnakatan <rnakatan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/21 02:24:55 by rnakatan          #+#    #+#             */
/*   Updated: 2024/08/21 02:24:58 by rnakatan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GAMES_H
# define GAMES_H
# include "error_manage.h"
# include "mlx.h"
# include "struct.h"
# include "utils.h"
# include <fcntl.h>
# include <stdio.h>
# define TILE_SIZE 128
# define WALL '1'
# define FLOOR '0'
# define PLAYER 'P'
# define GOAL 'E'
# define COLLECTIBLE 'C'
# define VISITED ','
# define KEY_ESC 65307
# define KEY_W 119
# define KEY_A 97
# define KEY_S 115
# define KEY_D 100
# define ESC
# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif
# define WALL_PATH "./assets/wall/wall.xpm"
# define FLOOR_PATH "./assets/floor/floor.xpm"
# define PLAYER_PATH "./assets/players/player.xpm"
# define GOAL_PATH "./assets/goal/goal.xpm"
# define COLLECTIBLE_PATH "./assets/collect/collect.xpm"

// exit.c
void		exit_game(t_game *game);
int			exit_success_game(t_game *game);
int			exit_failure_game(t_game *game);
void		free_map(char **map);
// init/create_map.c
void		*set_image(t_game *game, char *path, t_position *ptrs);
void		draw_image(t_game *game, t_position pos, void *img);
int			create_map(t_game *game);
// map/read_map.c
char		**read_map(char *filename);
char		*get_next_line(int fd);
// map/validate_map.c
int			is_invalid_map(char **map);
// map/flood_fill.c
int			has_unreachable_tile(char **map);
// map/tile.c
int			count_tile(char **map, char tile);
t_position	find_tile(char **map, char tile);
// set_player.c
void		set_player(t_game *game);
// player/hooks.c
void		set_hooks(t_game *game);
// action_check.c
void		what_is_press_key(int keycode, t_position *move);
int			goal_check(t_game *game, int x, int y);
int			move_check(t_game *game, int x, int y);
int			collectible_check(t_game *game, int x, int y);
#endif