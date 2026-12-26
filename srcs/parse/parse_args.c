/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_args.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rnakatan <rnakatan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 11:17:27 by rnakatan          #+#    #+#             */
/*   Updated: 2026/12/26 11:41:17 by rnakatan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parse_internal.h"

static int	has_map_extension(char *path)
{
	size_t	len;
	size_t	ext_len;

	len = ft_strlen(path);
	ext_len = ft_strlen(MAP_EXTENSION);
	if (len <= ext_len)
		return (0);
	return (ft_strnstr(&path[len - ext_len], MAP_EXTENSION, ext_len) != NULL);
}

int	parse_args(int argc, char **argv)
{
	if (argc != 2)
		return (put_error(ERR_USAGE), 1);
	if (!has_map_extension(argv[1]))
		return (put_error(ERR_EXTENSION), 1);
	return (0);
}
