/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   setup_game.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rnakatan <rnakatan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/09 21:24:29 by rnakatan          #+#    #+#             */
/*   Updated: 2026/12/26 11:20:38 by rnakatan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "game_internal.h"

void	setup_game(t_game *game)
{
	game->player.point = find_tile(game->map.body, PLAYER);
	game->player.cnt_collectibles = count_tile(game->map.body, COLLECTIBLE);
	game->player.cnt_moves = 0;
	draw_map(game);
}
