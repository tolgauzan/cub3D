/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tuzan <tuzan@student.42kocaeli.com.tr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/27 19:18:46 by tuzan             #+#    #+#             */
/*   Updated: 2025/11/27 19:18:46 by tuzan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "game.h"
#include "render.h"
#include "mlx.h"

static int	keep_in_range(int value, int min, int max)
{
	if (value < min)
		return (min);
	if (value > max)
		return (max);
	return (value);
}

static char	*get_pixel_addr(t_image *img, int x, int y)
{
	return (img->data_addr
		+ (y * img->line_len + x * (img->bits_per_pixel / 8)));
}

void	put_pixel(t_image *img, int x, int y, t_rgb color)
{
	char	*pixel_addr;

	if (x < 0 || x >= img->width || y < 0 || y >= img->height)
		return ;
	pixel_addr = get_pixel_addr(img, x, y);
	if (img->endian)
	{
		pixel_addr[0] = 0;
		pixel_addr[1] = color.r;
		pixel_addr[2] = color.g;
		pixel_addr[3] = color.b;
	}
	else
	{
		pixel_addr[0] = color.b;
		pixel_addr[1] = color.g;
		pixel_addr[2] = color.r;
		pixel_addr[3] = 0;
	}
}

void	put_pixel_texture(t_game *game, int x, int y, t_draw *draw)
{
	int		tex_x;
	int		tex_y;
	int		color;

	tex_x = keep_in_range(draw->tex_x, 0, draw->tex->width - 1);
	tex_y = keep_in_range((int)draw->tex_y, 0, draw->tex->height - 1);
	color = *(int *)get_pixel_addr(draw->tex, tex_x, tex_y);
	put_pixel(&game->frame, x, y, int_to_rgb(color));
}

void	display_frame(t_game *game)
{
	mlx_put_image_to_window(game->mlx.context, game->mlx.window,
		game->frame.mlx_image, 0, 0);
}
