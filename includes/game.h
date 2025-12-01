/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tuzan <tuzan@student.42kocaeli.com.tr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/19 15:35:18 by tuzan             #+#    #+#             */
/*   Updated: 2025/11/19 15:35:18 by tuzan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GAME_H
# define GAME_H

# define TITLE "cub3D"
# define SCREEN_W 1280
# define SCREEN_H 720
# define COLLISION_PADDING 0.2
# define DEFAULT_FOV_DEG 66.0
# define ROT_SPEED_DEG 120.0
# define MOVE_SPEED 3.2
# define FPS_LIMIT 144

# include "s_game.h"
# include "s_parse.h"

t_game	*init_game(t_file *file);
void	init_frame(t_image *frame, t_mlx *mlx, int width, int height);
void	init_textures(t_textures *textures, t_mlx *mlx, t_file *file);
void	init_map(t_map *map, t_file *file);
void	init_colors(t_colors *colors, t_file *file);
void	init_player(t_player *player, t_file *file);
void	init_time(t_time *time);
void	start_game(t_game *game);
void	move_player(t_game *game);
long	get_time_us(void);
void	update_time(t_game *game);
void	sync_frame(t_game *game);
double	get_delta_time_sec(t_game *game);
int		is_wall_at(t_game *game, double x, double y);
double	deg_to_rad(double degree);
t_rgb	int_to_rgb(int rgb);

#endif
