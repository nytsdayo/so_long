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

#include "player_internal.h"

static int	step_point(t_position *point, int keycode)
{
	static int			keys[DIRECTIONS] = {KEY_W, KEY_A, KEY_S, KEY_D};
	static t_position	steps[DIRECTIONS] = {{0, -1}, {-1, 0}, {0, 1}, {1, 0}};
	int					i;

	i = 0;
	while (i < DIRECTIONS)
	{
		if (keys[i] == keycode)
		{
			point->x += steps[i].x;
			point->y += steps[i].y;
			return (1);
		}
		i++;
	}
	return (0);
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
	ft_putstr_fd(MSG_MOVES, STDOUT_FILENO);
	ft_putnbr_fd(cnt_moves, STDOUT_FILENO);
	ft_putchar_fd('\n', STDOUT_FILENO);
}

void	move_player(t_game *game, int keycode)
{
	t_position	next;
	char		*tile;

	next = game->player.point;
	if (!step_point(&next, keycode))
		return ;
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
	{
		ft_putstr_fd(MSG_CLEAR, STDOUT_FILENO);
		exit_game(game, EXIT_SUCCESS);
	}
}
