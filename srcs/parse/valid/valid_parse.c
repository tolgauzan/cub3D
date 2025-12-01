/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   valid_parse.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tuzan <tuzan@student.42kocaeli.com.tr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/16 19:15:59 by tuzan             #+#    #+#             */
/*   Updated: 2025/11/16 19:15:59 by tuzan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parse.h"
#include "libft.h"
#include "gc.h"

int	all_elements_seen(t_file *file)
{
	int	i;

	i = 0;
	while (i < ELEM_COUNT)
	{
		if (!file->seen[i])
			return (0);
		i++;
	}
	return (1);
}

int	is_only_map_chars(char *line)
{
	int	i;

	i = 0;
	while (line[i])
	{
		if (!is_map_char(line[i]))
			return (0);
		i++;
	}
	return (1);
}

void	validate_id_space(char *line)
{
	if ((ft_strncmp(line, "NO", 2) == 0
			|| ft_strncmp(line, "SO", 2) == 0
			|| ft_strncmp(line, "WE", 2) == 0
			|| ft_strncmp(line, "EA", 2) == 0) && line[2] != ' ')
		gc_exit("Invalid texture line");
	if ((line[0] == 'F' || line[0] == 'C') && line[1] != ' ')
		gc_exit("Invalid color line");
}
