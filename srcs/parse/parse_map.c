/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rnakatan <rnakatan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 11:17:27 by rnakatan          #+#    #+#             */
/*   Updated: 2026/12/26 11:41:17 by rnakatan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parse_internal.h"

char	**parse_map(char *path)
{
	char	**body;

	body = read_map(path);
	if (!body)
		return (put_error(ERR_READ_MAP), NULL);
	if (is_invalid_map(body))
		return (free_map(body), NULL);
	return (body);
}
