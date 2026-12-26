/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tile.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rnakatan <rnakatan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 11:08:51 by rnakatan          #+#    #+#             */
/*   Updated: 2026/12/26 11:08:51 by rnakatan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "games.h"

int	count_tile(char **map, char tile)
{
	int	cnt;
	int	y;

	cnt = 0;
	y = 0;
	while (map[y])
	{
		cnt += ft_count_char(map[y], tile);
		y++;
	}
	return (cnt);
}

t_position	find_tile(char **map, char tile)
{
	t_position	pos;

	pos.y = 0;
	while (map[pos.y])
	{
		pos.x = 0;
		while (map[pos.y][pos.x])
		{
			if (map[pos.y][pos.x] == tile)
				return (pos);
			pos.x++;
		}
		pos.y++;
	}
	return ((t_position){0, 0});
}
