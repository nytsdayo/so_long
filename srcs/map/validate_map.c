/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate_map.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rnakatan <rnakatan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 11:08:51 by rnakatan          #+#    #+#             */
/*   Updated: 2026/12/26 11:08:51 by rnakatan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "games.h"

static int	has_invalid_count(char **map)
{
	int	players;
	int	goals;

	players = count_tile(map, PLAYER);
	goals = count_tile(map, GOAL);
	if (players > 1)
		return (put_error(ERR_MULTI_PLAYER), 1);
	if (players == 0)
		return (put_error(ERR_NO_PLAYER), 1);
	if (goals > 1)
		return (put_error(ERR_MULTI_GOAL), 1);
	if (goals == 0)
		return (put_error(ERR_NO_GOAL), 1);
	if (count_tile(map, COLLECTIBLE) == 0)
		return (put_error(ERR_NO_COLLECT), 1);
	return (0);
}

static int	is_open_border(char **map, t_position pos)
{
	if (pos.x == 0 || pos.y == 0 || !map[pos.y + 1] || !map[pos.y][pos.x + 1])
		return (map[pos.y][pos.x] != WALL);
	return (0);
}

static int	has_invalid_tile(char **map)
{
	t_position	pos;
	char		c;

	pos.y = 0;
	while (map[pos.y])
	{
		pos.x = 0;
		while (map[pos.y][pos.x])
		{
			c = map[pos.y][pos.x];
			if (is_open_border(map, pos) || (c != WALL && c != FLOOR
					&& c != COLLECTIBLE && c != GOAL && c != PLAYER))
				return (1);
			pos.x++;
		}
		pos.y++;
	}
	return (0);
}

int	is_invalid_map(char **map)
{
	if (has_invalid_count(map))
		return (1);
	if (ft_cnt_col(map) == 0 || has_invalid_tile(map)
		|| has_unreachable_tile(map))
		return (put_error(ERR_INVALID_MAP), 1);
	return (0);
}
