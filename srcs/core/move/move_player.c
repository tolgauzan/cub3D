/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   move_player.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tuzan <tuzan@student.42kocaeli.com.tr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/20 19:08:14 by tuzan             #+#    #+#             */
/*   Updated: 2025/11/20 19:08:14 by tuzan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "game.h"
#include "vector.h"

static double	get_padding(double dir)
{
	if (dir > 0)
		return (COLLISION_PADDING);
	return (-COLLISION_PADDING);
}

static void	apply_rotation(t_game *game, double angle)
{
	game->player.dir = vec2d_rotate(game->player.dir, angle);
	game->player.camera_plane = vec2d_rotate(game->player.camera_plane, angle);
}

static void	apply_movement(t_game *game, t_vec2d move)
{
	t_vec2d	pos;

	pos = game->player.pos;
	if (!is_wall_at(game, (pos.x + move.x + get_padding(move.x)), pos.y))
		pos.x += move.x;
	if (!is_wall_at(game, pos.x, (pos.y + move.y + get_padding(move.y))))
		pos.y += move.y;
	game->player.pos = pos;
}

void	move_player(t_game *game)
{
	t_vec2d	move;
	t_vec2d	forward;
	t_vec2d	right;
	double	step;
	double	rot;

	step = MOVE_SPEED * get_delta_time_sec(game);
	rot = deg_to_rad(ROT_SPEED_DEG * get_delta_time_sec(game));
	forward = vec2d_scale(game->player.dir, step);
	right = vec2d_perp(forward);
	move = (t_vec2d){0, 0};
	if (game->keys.w)
		move = vec2d_add(move, forward);
	if (game->keys.s)
		move = vec2d_sub(move, forward);
	if (game->keys.d)
		move = vec2d_add(move, right);
	if (game->keys.a)
		move = vec2d_sub(move, right);
	if (move.x != 0 || move.y != 0)
		apply_movement(game, move);
	if (game->keys.left)
		apply_rotation(game, -rot);
	if (game->keys.right)
		apply_rotation(game, rot);
}
