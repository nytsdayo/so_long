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
# define TILE_SIZE 128
# define WALL '1'
# define FLOOR '0'
# define PLAYER 'P'
# define GOAL 'E'
# define COLLECTIBLE 'C'
# define VISITED ','
// same order as t_image
# define TILES "10PEC"
# define KEY_ESC 65307
# define KEY_W 119
# define KEY_A 97
# define KEY_S 115
# define KEY_D 100
# define DIRECTIONS 4
# define EVENT_CLOSE 17
# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif
# define WALL_PATH "./assets/wall/wall.xpm"
# define FLOOR_PATH "./assets/floor/floor.xpm"
# define PLAYER_PATH "./assets/players/player.xpm"
# define GOAL_PATH "./assets/goal/goal.xpm"
# define COLLECTIBLE_PATH "./assets/collect/collect.xpm"

// game/
int			check_args(int argc, char **argv);
void		setup_game(t_game *game);
void		set_hooks(t_game *game);
void		run_game(t_game *game);
void		exit_game(t_game *game);
void		quit_game(t_game *game, char *message);

// map/
int			parse_map(t_map *map, char *path);
char		**read_map(char *filename);
char		*get_next_line(int fd);
int			is_invalid_map(char **map);
int			has_unreachable_tile(char **map);
int			count_tile(char **map, char tile);
t_position	find_tile(char **map, char tile);
void		free_map(char **map);

// graphics/
int			open_window(t_game *game);
int			load_images(void *mlx, void **images);
void		draw_map(t_game *game);
void		draw_image(t_game *game, t_position pos, void *image);
void		destroy_graphics(t_game *game);

// player/
void		move_player(t_game *game, int keycode);

#endif
