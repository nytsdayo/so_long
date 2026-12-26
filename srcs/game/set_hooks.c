/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   set_hooks.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rnakatan <rnakatan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/07 00:15:42 by rnakatan          #+#    #+#             */
/*   Updated: 2026/12/26 11:29:55 by rnakatan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "game_internal.h"

static int	handle_key(int keycode, t_game *game)
{
	if (keycode == KEY_ESC)
	{
		ft_putstr_fd(MSG_EXIT, STDOUT_FILENO);
		exit_game(game, EXIT_SUCCESS);
	}
	move_player(game, keycode);
	return (0);
}

static int	handle_close(t_game *game)
{
	ft_putstr_fd(MSG_GAME_OVER, STDOUT_FILENO);
	exit_game(game, EXIT_SUCCESS);
	return (0);
}

void	set_hooks(t_game *game)
{
	mlx_key_hook(game->win, handle_key, game);
	mlx_hook(game->win, EVENT_CLOSE, 0, handle_close, game);
}
