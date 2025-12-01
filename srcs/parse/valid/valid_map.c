/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   valid_map.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tuzan <tuzan@student.42kocaeli.com.tr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/16 21:03:36 by tuzan             #+#    #+#             */
/*   Updated: 2025/11/16 21:03:36 by tuzan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parse.h"

static int	is_at_edge(t_file *file, int x, int y)
{
	return (x <= 0 || x >= file->map_width - 1
		|| y <= 0 || y >= file->map_height - 1);
}

static int	has_space_around(char **map, int x, int y, char ch)
{
	return (map[y][x - 1] == ch || map[y][x + 1] == ch
		|| map[y - 1][x] == ch || map[y + 1][x] == ch);
}

int	validate_map(t_file *file)
{
	int		x;
	int		y;
	char	**map;

	if (!file || !file->map_normalized)
		return (0);
	map = file->map_normalized;
	y = 0;
	while (y < file->map_height)
	{
		x = 0;
		while (x < file->map_width)
		{
			if (is_floor_char(map[y][x]))
			{
				if (is_at_edge(file, x, y) || has_space_around(map, x, y, ' '))
					return (0);
			}
			x++;
		}
		y++;
	}
	return (1);
}
