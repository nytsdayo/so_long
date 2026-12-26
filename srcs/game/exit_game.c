/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit_game.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rnakatan <rnakatan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/10 02:15:09 by rnakatan          #+#    #+#             */
/*   Updated: 2026/12/26 11:17:27 by rnakatan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "games.h"

void	exit_game(t_game *game)
{
	if (game->map.body)
		free_map(game->map.body);
	destroy_graphics(game);
}

void	quit_game(t_game *game, char *message)
{
	ft_putstr_fd(message, 1);
	exit_game(game);
	exit(EXIT_SUCCESS);
}
