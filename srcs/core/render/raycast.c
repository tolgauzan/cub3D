/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tuzan <tuzan@student.42kocaeli.com.tr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/27 21:43:46 by tuzan             #+#    #+#             */
/*   Updated: 2025/11/27 21:43:46 by tuzan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "game.h"
#include "render.h"
#include "vector.h"
#include <math.h>

static void	perform_dda(t_game *game, t_ray *ray)
{
	while (!is_wall_at(game, ray->map.x, ray->map.y))
	{
		if (ray->side_dist.x < ray->side_dist.y)
		{
			ray->side_dist.x += ray->delta_dist.x;
			ray->map.x += ray->step.x;
			ray->side = HIT_X;
		}
		else
		{
			ray->side_dist.y += ray->delta_dist.y;
			ray->map.y += ray->step.y;
			ray->side = HIT_Y;
		}
	}
	if (ray->side == HIT_X)
		ray->perp_dist = ray->side_dist.x - ray->delta_dist.x;
	else
		ray->perp_dist = ray->side_dist.y - ray->delta_dist.y;
}

static void	calc_side_dist(t_game *game, t_ray *ray)
{
	if (ray->dir.x < 0)
	{
		ray->step.x = -1;
		ray->side_dist.x = (game->player.pos.x - ray->map.x)
			* ray->delta_dist.x;
	}
	else
	{
		ray->step.x = 1;
		ray->side_dist.x = (ray->map.x + 1.0 - game->player.pos.x)
			* ray->delta_dist.x;
	}
	if (ray->dir.y < 0)
	{
		ray->step.y = -1;
		ray->side_dist.y = (game->player.pos.y - ray->map.y)
			* ray->delta_dist.y;
	}
	else
	{
		ray->step.y = 1;
		ray->side_dist.y = (ray->map.y + 1.0 - game->player.pos.y)
			* ray->delta_dist.y;
	}
}

static void	calc_delta_dist(t_ray *ray)
{
	if (ray->dir.x == 0.0)
		ray->delta_dist.x = INFINITY;
	else
		ray->delta_dist.x = fabs(1.0 / ray->dir.x);
	if (ray->dir.y == 0.0)
		ray->delta_dist.y = INFINITY;
	else
		ray->delta_dist.y = fabs(1.0 / ray->dir.y);
}

static void	calc_ray_dir(t_game *game, t_ray *ray, int x)
{
	t_vec2d	camera_offset;
	double	ratio;
	double	scaled;

	ratio = (double)x / game->frame.width;
	scaled = (ratio * 2.0) - 1.0;
	camera_offset = vec2d_scale(game->player.camera_plane, scaled);
	ray->dir = vec2d_add(game->player.dir, camera_offset);
}

void	cast_ray(t_game *game, t_ray *ray, int x)
{
	ray->map.x = (int)game->player.pos.x;
	ray->map.y = (int)game->player.pos.y;
	calc_ray_dir(game, ray, x);
	calc_delta_dist(ray);
	calc_side_dist(game, ray);
	perform_dda(game, ray);
}
