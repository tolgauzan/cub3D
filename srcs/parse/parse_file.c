/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_file.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tuzan <tuzan@student.42kocaeli.com.tr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/16 18:46:55 by tuzan             #+#    #+#             */
/*   Updated: 2025/11/16 18:46:55 by tuzan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parse.h"
#include "libft.h"
#include "gc.h"

static void	process_map_line(t_file *file, char *line)
{
	char	*trimmed_line;
	int		first_nsp;
	int		last_nsp;
	int		i;

	if (!all_elements_seen(file))
		gc_exit("Map found before all elements defined");
	trimmed_line = gc_register(ft_strtrim(line, "\r\n"));
	if (is_empty_str(trimmed_line))
		gc_exit("Invalid map line");
	first_nsp = -1;
	last_nsp = -1;
	i = -1;
	while (trimmed_line[++i])
	{
		validate_map_char(file, trimmed_line[i], i);
		update_line_padding(trimmed_line[i], i, &first_nsp, &last_nsp);
	}
	update_map_trim(file, first_nsp, last_nsp);
	increment_map_height(file);
	add_front_rev_map(file, trimmed_line, i);
}

static void	process_element_line(t_file *file, char *line)
{
	char	*trimmed_line;

	trimmed_line = gc_register(ft_strtrim(line, " \r\n"));
	if (is_empty_str(trimmed_line))
	{
		gc_free(trimmed_line);
		return ;
	}
	if (parse_element(file, trimmed_line))
	{
		if (is_only_map_chars(trimmed_line))
		{
			gc_free(trimmed_line);
			file->state = STATE_MAP;
			process_map_line(file, line);
			return ;
		}
		gc_exit("Invalid element line");
	}
	gc_free(trimmed_line);
}

static void	parse_file_and_validate(t_file *file, int fd)
{
	char	*line;

	file->state = STATE_ELEMENTS;
	line = gc_gnl(fd);
	if (!line)
		gc_exit("File is empty");
	while (line)
	{
		if (file->state == STATE_MAP)
			process_map_line(file, line);
		else
			process_element_line(file, line);
		gc_free(line);
		line = gc_gnl(fd);
	}
	validate_parse_final(file);
	validate_map_and_build(file);
}

static t_file	*init_file(void)
{
	t_file	*file;

	file = gc_register(ft_calloc(1, sizeof(t_file)));
	file->floor_rgb = -1;
	file->ceil_rgb = -1;
	file->map_trim_start = -1;
	file->map_trim_end = -1;
	return (file);
}

t_file	*load_file(char *path)
{
	t_file	*file;
	int		fd;

	file = init_file();
	fd = gc_open_fd(path);
	parse_file_and_validate(file, fd);
	gc_close_fd();
	return (file);
}
