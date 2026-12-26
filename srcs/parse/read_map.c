/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read_map.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rnakatan <rnakatan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/08 22:10:39 by rnakatan          #+#    #+#             */
/*   Updated: 2024/07/21 07:19:39 by rnakatan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parse_internal.h"

static char	**grow_map(char **map, int size)
{
	char	**new_map;

	new_map = ft_realloc(map, sizeof(char *) * size,
			sizeof(char *) * (size + 1));
	if (new_map)
		return (new_map);
	free(map[size - 1]);
	map[size - 1] = NULL;
	free_map(map);
	return (NULL);
}

char	**read_map(char *filename)
{
	int		fd;
	int		i;
	char	**map;

	fd = open(filename, O_RDONLY);
	if (fd < 0)
		return (NULL);
	map = malloc(sizeof(char *) * 1);
	if (!map)
		return (close(fd), NULL);
	i = 0;
	map[i] = get_next_line(fd);
	while (map[i] != NULL)
	{
		if (ft_strchr(map[i], '\n') != NULL)
			map[i][ft_strlen(map[i]) - 1] = '\0';
		i++;
		map = grow_map(map, i);
		if (map == NULL)
			return (close(fd), NULL);
		map[i] = get_next_line(fd);
	}
	close(fd);
	return (map);
}
