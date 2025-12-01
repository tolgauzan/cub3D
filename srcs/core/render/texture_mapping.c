/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture_mapping.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tuzan <tuzan@student.42kocaeli.com.tr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/28 23:33:15 by tuzan             #+#    #+#             */
/*   Updated: 2025/11/28 23:33:15 by tuzan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "game.h"
#include "render.h"
#include "vector.h"
#include <math.h>

static t_image	*get_texture(t_game *game, t_ray *ray)
{
	if (ray->side == HIT_X)
	{
		if (ray->dir.x < 0)
			return (&game->textures.west);
		else
			return (&game->textures.east);
	}
	else
	{
		if (ray->dir.y < 0)
			return (&game->textures.north);
		else
			return (&game->textures.south);
	}
}

static int	get_texture_x(t_game *game, t_ray *ray, t_image *tex)
{
	t_vec2d	hit;
	double	hit_decimal;
	int		tex_x;

	hit = vec2d_add(game->player.pos, vec2d_scale(ray->dir, ray->perp_dist));
	if (ray->side == HIT_X)
		hit_decimal = hit.y - floor(hit.y);
	else
		hit_decimal = hit.x - floor(hit.x);
	tex_x = (int)(hit_decimal * tex->width);
	if ((ray->side == HIT_X && ray->dir.x < 0)
		|| (ray->side == HIT_Y && ray->dir.y > 0))
		tex_x = tex->width - tex_x - 1;
	return (tex_x);
}

static void	calc_texture(t_game *game, t_ray *ray, t_draw *draw)
{
	draw->tex = get_texture(game, ray);
	draw->tex_x = get_texture_x(game, ray, draw->tex);
	draw->tex_step_y = (1.0 * draw->tex->height) / draw->wall_height;
	draw->tex_y = (draw->start_y - (game->frame.height / 2)
			+ (draw->wall_height / 2)) * draw->tex_step_y;
}

static void	calc_wall(t_game *game, t_ray *ray, t_draw *draw)
{
	int	screen_mid;
	int	wall_half_height;

	draw->wall_height = (int)(game->frame.height / ray->perp_dist);
	screen_mid = game->frame.height / 2;
	wall_half_height = draw->wall_height / 2;
	draw->start_y = screen_mid - wall_half_height;
	draw->end_y = screen_mid + wall_half_height;
	if (draw->start_y < 0)
		draw->start_y = 0;
	if (draw->end_y >= game->frame.height)
		draw->end_y = game->frame.height - 1;
}

void	texture_mapping(t_game *game, t_ray *ray, t_draw *draw)
{
	calc_wall(game, ray, draw);
	calc_texture(game, ray, draw);
}
