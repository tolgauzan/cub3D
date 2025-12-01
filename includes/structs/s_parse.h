/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   s_parse.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tuzan <tuzan@student.42kocaeli.com.tr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/16 11:46:36 by tuzan             #+#    #+#             */
/*   Updated: 2025/11/16 11:46:36 by tuzan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef S_PARSE_H
# define S_PARSE_H

typedef enum e_parse_state
{
	STATE_ELEMENTS,
	STATE_MAP,
}	t_parse_state;

typedef enum e_parse_elem
{
	NORTH,
	SOUTH,
	WEST,
	EAST,
	FLOOR,
	CEIL,
	ELEM_COUNT
}	t_parse_elem;

typedef struct s_map_node
{
	char				*line;
	int					length;
	struct s_map_node	*next;
}	t_map_node;

typedef struct s_file
{
	char			*north_path;
	char			*south_path;
	char			*west_path;
	char			*east_path;
	int				floor_rgb;
	int				ceil_rgb;
	int				seen[ELEM_COUNT];
	int				player_x;
	int				player_y;
	char			player_dir_char;
	int				player_count;
	t_map_node		*rev_map_lines;
	char			**map_normalized;
	int				map_height;
	int				map_width;
	int				map_trim_start;
	int				map_trim_end;
	t_parse_state	state;
}	t_file;

#endif
