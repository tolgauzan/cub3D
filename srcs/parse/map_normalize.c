/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_normalize.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tuzan <tuzan@student.42kocaeli.com.tr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/16 20:53:06 by tuzan             #+#    #+#             */
/*   Updated: 2025/11/16 20:53:06 by tuzan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parse.h"
#include "gc.h"

void	add_front_rev_map(t_file *file, char *line, int length)
{
	t_map_node	*node;

	node = gc_malloc(sizeof(t_map_node));
	node->line = line;
	node->length = length;
	node->next = file->rev_map_lines;
	file->rev_map_lines = node;
}

static void	normalize_map_line(t_file *file, char *line, int length, int y)
{
	int	x;
	int	src_x;

	file->map_normalized[y] = gc_malloc(sizeof(char) * (file->map_width + 1));
	x = 0;
	while (x < file->map_width)
	{
		src_x = x + file->map_trim_start;
		if (src_x < length && src_x <= file->map_trim_end)
		{
			if (is_player_char(line[src_x]))
				file->map_normalized[y][x] = '0';
			else
				file->map_normalized[y][x] = line[src_x];
		}
		else
			file->map_normalized[y][x] = ' ';
		x++;
	}
	file->map_normalized[y][file->map_width] = '\0';
}

static void	normalize_and_free_rev_map(t_file *file)
{
	t_map_node	*node;
	t_map_node	*next;
	int			y;

	file->map_normalized = gc_malloc(sizeof(char *) * (file->map_height + 1));
	y = file->map_height - 1;
	node = file->rev_map_lines;
	while (node)
	{
		next = node->next;
		normalize_map_line(file, node->line, node->length, y);
		y--;
		gc_free(node->line);
		gc_free(node);
		node = next;
	}
	file->rev_map_lines = NULL;
	file->map_normalized[file->map_height] = NULL;
}

void	validate_map_and_build(t_file *file)
{
	update_map_width_and_player(file);
	normalize_and_free_rev_map(file);
	if (!validate_map(file))
		gc_exit("Map enclosed by walls floors cannot touch empty spaces");
}
