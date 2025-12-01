/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tuzan <tuzan@student.42kocaeli.com.tr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/16 11:45:43 by tuzan             #+#    #+#             */
/*   Updated: 2025/11/16 11:45:43 by tuzan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSE_H
# define PARSE_H

# include "s_parse.h"

# define MAX_MAP_WIDTH 10000
# define MAX_MAP_HEIGHT 10000

int		is_space(char ch);
int		is_empty_str(char *str);
int		is_player_char(char ch);
int		is_floor_char(char ch);
int		is_map_char(char ch);
int		str_count_char(char *str, char ch);
int		str_equal(char *str1, char *str2);
int		str_starts_with(char *str, char *prefix);
int		str_ends_with(char *str, char *suffix);
void	gc_free_split(char **split);
char	**gc_split(char const *str, char ch);
char	*gc_gnl(int fd);
int		file_exists(char *path);
int		is_only_map_chars(char *line);
int		validate_args(int argc, char **argv);
int		wall_names_unique(t_file *file);
int		all_elements_seen(t_file *file);
int		validate_map(t_file *file);
void	validate_parse_final(t_file *file);
void	validate_id_space(char *line);
void	validate_map_and_build(t_file *file);
void	validate_map_char(t_file *file, char ch, int i);
void	update_line_padding(char ch, int i, int *first_nsp, int *last_nsp);
void	update_map_trim(t_file *file, int first_nsp, int last_nsp);
void	increment_map_height(t_file *file);
void	update_map_width_and_player(t_file *file);
void	add_front_rev_map(t_file *file, char *line, int length);
int		parse_element(t_file *file, char *line);
t_file	*load_file(char *path);

#endif
