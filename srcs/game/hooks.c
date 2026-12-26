/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hooks.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rnakatan <rnakatan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/07 00:15:42 by rnakatan          #+#    #+#             */
/*   Updated: 2026/12/26 11:17:27 by rnakatan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "games.h"

static int	handle_key(int keycode, t_game *game)
{
	if (keycode == KEY_ESC)
		quit_game(game, "Exit game\n");
	else if (keycode == KEY_W || keycode == KEY_A || keycode == KEY_S
		|| keycode == KEY_D)
		move_player(game, keycode);
	return (0);
}

static int	handle_close(t_game *game)
{
	quit_game(game, "GAME OVER!!!\n");
	return (0);
}

void	set_hooks(t_game *game)
{
	mlx_key_hook(game->win, handle_key, game);
	mlx_hook(game->win, EVENT_CLOSE, 0, handle_close, game);
}
