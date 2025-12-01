/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   s_game.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tuzan <tuzan@student.42kocaeli.com.tr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/19 15:36:40 by tuzan             #+#    #+#             */
/*   Updated: 2025/11/19 15:36:40 by tuzan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef S_GAME_H
# define S_GAME_H

# include "s_vector.h"
# include "s_image.h"

typedef struct s_textures
{
	t_image	north;
	t_image	south;
	t_image	east;
	t_image	west;
}	t_textures;

typedef struct s_rgb
{
	unsigned char	r;
	unsigned char	g;
	unsigned char	b;
}	t_rgb;

typedef struct s_colors
{
	t_rgb	floor;
	t_rgb	ceiling;
}	t_colors;

typedef struct s_map
{
	char	**grid;
	int		width;
	int		height;
}	t_map;

typedef struct s_player
{
	t_vec2d	pos;
	t_vec2d	dir;
	t_vec2d	camera_plane;
	double	fov;
}	t_player;

typedef struct s_key
{
	int	w;
	int	a;
	int	s;
	int	d;
	int	left;
	int	right;
	int	esc;
}	t_key;

typedef struct s_mlx
{
	void	*context;
	void	*window;
}	t_mlx;

typedef struct s_time
{
	long	last_frame_start_us;
	long	delta_time_us;
	long	fps_target_us;
}	t_time;

typedef struct s_game
{
	t_mlx		mlx;
	t_image		frame;
	t_textures	textures;
	t_colors	colors;
	t_map		map;
	t_player	player;
	t_time		time;
	t_key		keys;
}	t_game;

#endif
