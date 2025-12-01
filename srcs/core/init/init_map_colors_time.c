/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_map_colors_time.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tuzan <tuzan@student.42kocaeli.com.tr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/19 19:28:46 by tuzan             #+#    #+#             */
/*   Updated: 2025/11/19 19:28:46 by tuzan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "game.h"

void	init_colors(t_colors *colors, t_file *file)
{
	colors->floor = int_to_rgb(file->floor_rgb);
	colors->ceiling = int_to_rgb(file->ceil_rgb);
}

void	init_map(t_map *map, t_file *file)
{
	map->grid = file->map_normalized;
	map->width = file->map_width;
	map->height = file->map_height;
}

void	init_time(t_time *time)
{
	time->last_frame_start_us = get_time_us();
	time->delta_time_us = 0;
	if (FPS_LIMIT < 10 || FPS_LIMIT > 240)
		time->fps_target_us = (long)(1e6 / 60);
	else
		time->fps_target_us = (long)(1e6 / FPS_LIMIT);
}
