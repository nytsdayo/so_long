/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   count_tile.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rnakatan <rnakatan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 11:29:55 by rnakatan          #+#    #+#             */
/*   Updated: 2026/12/26 11:29:55 by rnakatan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "map_internal.h"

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
