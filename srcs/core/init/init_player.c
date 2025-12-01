/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_player.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tuzan <tuzan@student.42kocaeli.com.tr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/19 21:19:12 by tuzan             #+#    #+#             */
/*   Updated: 2025/11/19 21:19:12 by tuzan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "game.h"
#include "vector.h"
#include <math.h>

static void	set_player_fov_degree(t_player *player)
{
	double	aspect_ratio;
	double	fov;

	aspect_ratio = (double)SCREEN_W / (double)SCREEN_H;
	fov = DEFAULT_FOV_DEG * (aspect_ratio / (16.0 / 9.0));
	if (fov > 110.0)
		fov = 110.0;
	if (fov < 50)
		fov = 50;
	player->fov = fov;
}

static void	set_player_camera_plane(t_player *player)
{
	double	half_plane_lenght;
	t_vec2d	right_perp;

	half_plane_lenght = tan(deg_to_rad(player->fov) / 2.0) * 1;
	right_perp = vec2d_perp(player->dir);
	player->camera_plane = vec2d_scale(right_perp, half_plane_lenght);
}

static void	set_player_direction(t_player *player, t_file *file)
{
	if (file->player_dir_char == 'N')
		player->dir = (t_vec2d){0.0, -1.0};
	else if (file->player_dir_char == 'S')
		player->dir = (t_vec2d){0.0, 1.0};
	else if (file->player_dir_char == 'E')
		player->dir = (t_vec2d){1.0, 0.0};
	else
		player->dir = (t_vec2d){-1.0, 0.0};
}

static void	set_player_start_position(t_player *player, t_file *file)
{
	player->pos.x = file->player_x + 0.5;
	player->pos.y = file->player_y + 0.5;
}

void	init_player(t_player *player, t_file *file)
{
	set_player_fov_degree(player);
	set_player_start_position(player, file);
	set_player_direction(player, file);
	set_player_camera_plane(player);
}
