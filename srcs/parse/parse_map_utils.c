/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tuzan <tuzan@student.42kocaeli.com.tr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/16 19:53:11 by tuzan             #+#    #+#             */
/*   Updated: 2025/11/16 19:53:11 by tuzan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parse.h"
#include "gc.h"

void	update_map_width_and_player(t_file *file)
{
	if (file->map_trim_start == -1 || file->map_trim_end == -1)
		gc_exit("Map is missing or empty");
	file->map_width = file->map_trim_end - file->map_trim_start + 1;
	file->player_x -= file->map_trim_start;
}

void	increment_map_height(t_file *file)
{
	if (file->map_height >= MAX_MAP_HEIGHT)
		gc_exit("Map is to big (Height limit exceeded)");
	file->map_height++;
}

void	update_map_trim(t_file *file, int first_nsp, int last_nsp)
{
	if (first_nsp != -1)
	{
		if (file->map_trim_start == -1 || first_nsp < file->map_trim_start)
			file->map_trim_start = first_nsp;
		if (file->map_trim_end == -1 || last_nsp > file->map_trim_end)
			file->map_trim_end = last_nsp;
	}
}

void	update_line_padding(char ch, int i, int *first_nsp, int *last_nsp)
{
	if (!is_space(ch))
	{
		if (*first_nsp == -1)
			*first_nsp = i;
		*last_nsp = i;
	}
}

void	validate_map_char(t_file *file, char ch, int i)
{
	if (i >= MAX_MAP_WIDTH)
		gc_exit("Map line too long (Width limit exceeded)");
	if (!is_map_char(ch))
		gc_exit("Invalid map character");
	if (is_player_char(ch))
	{
		file->player_count++;
		file->player_dir_char = ch;
		file->player_x = i;
		file->player_y = file->map_height;
		if (file->player_count > 1)
			gc_exit("Multiple players in map");
	}
}
