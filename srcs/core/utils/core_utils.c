/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   core_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tuzan <tuzan@student.42kocaeli.com.tr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/24 22:05:10 by tuzan             #+#    #+#             */
/*   Updated: 2025/11/24 22:05:10 by tuzan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "game.h"
#include <math.h>

double	deg_to_rad(double degree)
{
	return (degree * (M_PI / 180.0));
}

t_rgb	int_to_rgb(int rgb)
{
	t_rgb	color;

	color.r = (rgb >> 16) & 255;
	color.g = (rgb >> 8) & 255;
	color.b = rgb & 255;
	return (color);
}

int	is_wall_at(t_game *game, double x, double y)
{
	if (x < 0 || x >= game->map.width || y < 0 || y >= game->map.height)
		return (1);
	return (game->map.grid[(int)y][(int)x] == '1');
}
