/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit_game.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rnakatan <rnakatan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/10 02:15:09 by rnakatan          #+#    #+#             */
/*   Updated: 2026/12/26 11:41:17 by rnakatan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "game_internal.h"

void	exit_game(t_game *game, int status)
{
	free_map(game->map.body);
	destroy_graphics(game);
	exit(status);
}
