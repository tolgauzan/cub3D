/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   valid_file.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tuzan <tuzan@student.42kocaeli.com.tr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/16 13:56:47 by tuzan             #+#    #+#             */
/*   Updated: 2025/11/16 13:56:47 by tuzan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parse.h"
#include "libft.h"
#include "error.h"
#include "gc.h"
#include <unistd.h>
#include <fcntl.h>

static char	*get_filename(char *path)
{
	char	*last_slash;

	if (!path)
		return (path);
	last_slash = ft_strrchr(path, '/');
	if (last_slash)
		return (last_slash + 1);
	return (path);
}

int	wall_names_unique(t_file *file)
{
	char	*paths[4];
	int		i;
	int		j;

	if (!file->north_path || !file->south_path
		|| !file->east_path || !file->west_path)
		return (0);
	paths[0] = file->north_path;
	paths[1] = file->south_path;
	paths[2] = file->west_path;
	paths[3] = file->east_path;
	i = 0;
	while (i < 4)
	{
		j = i + 1;
		while (j < 4)
		{
			if (str_equal(get_filename(paths[i]), get_filename(paths[j])))
				return (0);
			j++;
		}
		i++;
	}
	return (1);
}

int	file_exists(char *path)
{
	int	fd;

	if (!path)
		return (0);
	fd = open(path, O_RDONLY);
	if (fd == -1)
		return (0);
	close(fd);
	return (1);
}

void	validate_parse_final(t_file *file)
{
	if (!file->north_path || !file->south_path
		|| !file->west_path || !file->east_path)
		gc_exit("Missing texture path (NO/SO/WE/EA)");
	if (file->floor_rgb == -1
		|| file->ceil_rgb == -1)
		gc_exit("Missing color definition (Floor/Ceil)");
	if (!wall_names_unique(file))
		gc_exit("Wall textures must be different");
	if (file->floor_rgb == file->ceil_rgb)
		gc_exit("Floor and ceiling colors must differ");
	if (!file->rev_map_lines)
		gc_exit("Map is missing or empty");
	if (file->player_count != 1)
		gc_exit("Map must have exactly one player");
}

int	validate_args(int argc, char **argv)
{
	if (argc < 2)
		return (print_error("Missing map file argument"));
	if (argc > 2)
		return (print_error("Too many arguments"));
	if (!argv[1] || argv[1][0] == '\0')
		return (print_error("Map file argument is empty"));
	if (!str_ends_with(argv[1], ".cub"))
		return (print_error("Invalid file extension .cub"));
	return (0);
}
