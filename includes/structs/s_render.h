/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   s_render.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tuzan <tuzan@student.42kocaeli.com.tr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/24 17:17:53 by tuzan             #+#    #+#             */
/*   Updated: 2025/11/24 17:17:53 by tuzan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef S_RENDER_H
# define S_RENDER_H

# include "s_vector.h"
# include "s_image.h"

typedef enum e_hit_side
{
	HIT_X,
	HIT_Y
}	t_hit_side;

typedef struct s_ray
{
	t_vec2d		dir;
	t_vec2i		step;
	t_vec2i		map;
	t_vec2d		side_dist;
	t_vec2d		delta_dist;
	double		perp_dist;
	t_hit_side	side;
}	t_ray;

typedef struct s_draw
{
	int			wall_height;
	int			start_y;
	int			end_y;
	t_image		*tex;
	int			tex_x;
	double		tex_y;
	double		tex_step_y;
}	t_draw;

#endif
