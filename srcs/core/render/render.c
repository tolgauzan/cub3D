/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tuzan <tuzan@student.42kocaeli.com.tr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/27 18:53:07 by tuzan             #+#    #+#             */
/*   Updated: 2025/11/27 18:53:07 by tuzan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "game.h"
#include "render.h"

void	render_frame(t_game *game)
{
	t_ray	ray;
	t_draw	draw;
	int		x;
	int		y;

	x = -1;
	while (++x < game->frame.width)
	{
		cast_ray(game, &ray, x);
		texture_mapping(game, &ray, &draw);
		y = -1;
		while (++y < game->frame.height)
		{
			if (y < draw.start_y)
				put_pixel(&game->frame, x, y, game->colors.ceiling);
			else if (y > draw.end_y)
				put_pixel(&game->frame, x, y, game->colors.floor);
			else
			{
				put_pixel_texture(game, x, y, &draw);
				draw.tex_y += draw.tex_step_y;
			}
		}
	}
}
