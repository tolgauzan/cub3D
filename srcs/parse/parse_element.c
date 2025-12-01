/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_element.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tuzan <tuzan@student.42kocaeli.com.tr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/16 19:20:42 by tuzan             #+#    #+#             */
/*   Updated: 2025/11/16 19:20:42 by tuzan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parse.h"
#include "libft.h"
#include "gc.h"

static int	parse_color_value(char *str)
{
	int	number;
	int	i;

	number = 0;
	i = 0;
	if (is_empty_str(str))
		return (-3);
	while (str[i])
	{
		if (!ft_isdigit(str[i]))
			return (-2);
		number = number * 10 + (str[i] - '0');
		if (number > 255)
			return (-1);
		i++;
	}
	return (number);
}

static void	parse_color_part(int *colors, char *line)
{
	char	**parts;
	char	*trimmed_part;
	int		i;

	parts = gc_split(line + 2, ',');
	if (!parts[0] || !parts[1] || !parts[2] || parts[3] != NULL)
		gc_exit("Invalid color format (expected R,G,B)");
	i = 0;
	while (parts[i] && i < 3)
	{
		trimmed_part = gc_register(ft_strtrim(parts[i], " "));
		colors[i] = parse_color_value(trimmed_part);
		if (colors[i] == -3)
			gc_exit("Color value is empty");
		if (colors[i] == -2)
			gc_exit("Color value contains non-numeric characters");
		if (colors[i] == -1)
			gc_exit("Color value is out of range (0-255)");
		gc_free(trimmed_part);
		i++;
	}
	gc_free_split(parts);
}

static int	parse_color(int *rgb, char *line, int *seen)
{
	int		colors[3];

	if (*seen)
		gc_exit("Duplicate color definition");
	if (str_count_char(line, ',') != 2)
		gc_exit("Invalid color format (expected R,G,B)");
	parse_color_part(colors, line);
	*rgb = (colors[0] << 16) | (colors[1] << 8) | colors[2];
	*seen = 1;
	return (0);
}

static int	parse_texture(char **dest, char *line, int *seen)
{
	char	*path;

	if (*seen)
		gc_exit("Duplicate texture definition");
	path = gc_register(ft_strtrim(line + 3, " "));
	if (is_empty_str(path))
		gc_exit("Texture path is empty");
	if (!str_ends_with(path, ".xpm"))
		gc_exit("Texture path must have .xpm extension");
	if (!file_exists(path))
		gc_exit("Texture file not found");
	*dest = path;
	*seen = 1;
	return (0);
}

int	parse_element(t_file *file, char *line)
{
	validate_id_space(line);
	if (str_starts_with(line, "NO "))
		return (parse_texture(&file->north_path, line, &file->seen[NORTH]));
	if (str_starts_with(line, "SO "))
		return (parse_texture(&file->south_path, line, &file->seen[SOUTH]));
	if (str_starts_with(line, "WE "))
		return (parse_texture(&file->west_path, line, &file->seen[WEST]));
	if (str_starts_with(line, "EA "))
		return (parse_texture(&file->east_path, line, &file->seen[EAST]));
	if (str_starts_with(line, "F "))
		return (parse_color(&file->floor_rgb, line, &file->seen[FLOOR]));
	if (str_starts_with(line, "C "))
		return (parse_color(&file->ceil_rgb, line, &file->seen[CEIL]));
	return (1);
}
