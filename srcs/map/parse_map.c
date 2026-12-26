/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rnakatan <rnakatan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 11:17:27 by rnakatan          #+#    #+#             */
/*   Updated: 2026/12/26 11:20:38 by rnakatan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "map_internal.h"

int	parse_map(t_map *map, char *path)
{
	map->body = read_map(path);
	if (!map->body)
		return (put_error(ERR_READ_MAP), 1);
	if (is_invalid_map(map->body))
		return (free_map(map->body), 1);
	map->width = ft_cnt_col(map->body);
	map->height = ft_cnt_row(map->body);
	return (0);
}
