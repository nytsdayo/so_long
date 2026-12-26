/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   has_unreachable_tile.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rnakatan <rnakatan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 11:08:51 by rnakatan          #+#    #+#             */
/*   Updated: 2026/12/26 11:29:55 by rnakatan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parse_internal.h"

static char	**copy_map(char **map)
{
	char	**copy;
	int		i;

	i = 0;
	copy = ft_calloc(ft_cnt_row(map) + 1, sizeof(char *));
	if (!copy)
		return (NULL);
	while (map[i])
	{
		copy[i] = ft_strdup(map[i]);
		if (!copy[i])
			return (free_map(copy), NULL);
		i++;
	}
	return (copy);
}

static void	flood_fill(char **map, t_position pos)
{
	if (pos.x < 0 || pos.y < 0 || !map[pos.y] || !map[pos.y][pos.x])
		return ;
	if (map[pos.y][pos.x] == WALL || map[pos.y][pos.x] == VISITED)
		return ;
	map[pos.y][pos.x] = VISITED;
	flood_fill(map, (t_position){pos.x + 1, pos.y});
	flood_fill(map, (t_position){pos.x - 1, pos.y});
	flood_fill(map, (t_position){pos.x, pos.y + 1});
	flood_fill(map, (t_position){pos.x, pos.y - 1});
}

int	has_unreachable_tile(char **map)
{
	char	**filled;
	int		rest;

	filled = copy_map(map);
	if (!filled)
		return (1);
	flood_fill(filled, find_tile(filled, PLAYER));
	rest = count_tile(filled, FLOOR) + count_tile(filled, GOAL)
		+ count_tile(filled, COLLECTIBLE);
	free_map(filled);
	return (rest > 0);
}
