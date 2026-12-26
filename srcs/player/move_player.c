/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   move_player.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rnakatan <rnakatan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/12 22:21:54 by rnakatan          #+#    #+#             */
/*   Updated: 2026/12/26 11:17:27 by rnakatan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "games.h"

static t_position	get_next_point(t_position point, int keycode)
{
	if (keycode == KEY_W)
		point.y--;
	else if (keycode == KEY_S)
		point.y++;
	else if (keycode == KEY_A)
		point.x--;
	else if (keycode == KEY_D)
		point.x++;
	return (point);
}

static void	redraw_left_tile(t_game *game, t_position point)
{
	if (game->map.body[point.y][point.x] == GOAL)
		draw_image(game, point, game->images[IMG_GOAL]);
	else
		draw_image(game, point, game->images[IMG_FLOOR]);
}

static void	print_moves(int cnt_moves)
{
	ft_putstr_fd("cnt_moves: ", 1);
	ft_putnbr_fd(cnt_moves, 1);
	ft_putchar_fd('\n', 1);
}

void	move_player(t_game *game, int keycode)
{
	t_position	next;
	char		*tile;

	next = get_next_point(game->player.point, keycode);
	tile = &game->map.body[next.y][next.x];
	if (*tile == WALL)
		return ;
	redraw_left_tile(game, game->player.point);
	draw_image(game, next, game->images[IMG_PLAYER]);
	game->player.point = next;
	if (*tile == COLLECTIBLE)
	{
		*tile = FLOOR;
		game->player.cnt_collectibles--;
	}
	game->player.cnt_moves++;
	print_moves(game->player.cnt_moves);
	if (*tile == GOAL && game->player.cnt_collectibles == 0)
		quit_game(game, "CLEAR!!!\n");
}
