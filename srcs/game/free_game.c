/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_game.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rnakatan <rnakatan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 11:44:04 by rnakatan          #+#    #+#             */
/*   Updated: 2026/12/26 11:44:04 by rnakatan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "game_internal.h"

void	free_game(t_game *game)
{
	free_map(game->map.body);
	destroy_graphics(game);
}
