/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_internal.h                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rnakatan <rnakatan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 11:34:56 by rnakatan          #+#    #+#             */
/*   Updated: 2026/12/26 11:34:56 by rnakatan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSE_INTERNAL_H
# define PARSE_INTERNAL_H
# include "games.h"
# include <fcntl.h>
# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif
# define VISITED ','
# define MAP_EXTENSION ".ber"
# define ERR_USAGE "Error\nUsage: ./so_long <mappath>\n"
# define ERR_EXTENSION "Error\nInvalid file extension\n"
# define ERR_READ_MAP "Error\nFailed to read map\n"
# define ERR_INVALID_MAP "Error\nInvalid map\n"
# define ERR_MULTI_PLAYER "Error\nMultiple players\n"
# define ERR_MULTI_GOAL "Error\nMultiple goals\n"
# define ERR_NO_PLAYER "Error\nPlayer not found\n"
# define ERR_NO_GOAL "Error\nGoal not found\n"
# define ERR_NO_COLLECT "Error\nCollectible not found\n"

char	**read_map(char *filename);
char	*get_next_line(int fd);
int		is_invalid_map(char **map);
int		has_unreachable_tile(char **map);

#endif
