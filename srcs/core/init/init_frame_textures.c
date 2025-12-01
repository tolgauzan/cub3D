/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_frame_textures.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tuzan <tuzan@student.42kocaeli.com.tr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/19 19:43:26 by tuzan             #+#    #+#             */
/*   Updated: 2025/11/19 19:43:26 by tuzan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "game.h"
#include "mlx.h"
#include "gc.h"

static void	load_texture(t_image *texture, t_mlx *mlx, char *path)
{
	texture->mlx_image = mlx_xpm_file_to_image(mlx->context, path,
			&texture->width, &texture->height);
	if (!texture->mlx_image)
		gc_exit("Failed to load texture");
	texture->data_addr = mlx_get_data_addr(texture->mlx_image,
			&texture->bits_per_pixel, &texture->line_len, &texture->endian);
	if (!texture->data_addr)
		gc_exit("Failed to get texture pixel data");
}

void	init_textures(t_textures *textures, t_mlx *mlx, t_file *file)
{
	load_texture(&textures->north, mlx, file->north_path);
	load_texture(&textures->south, mlx, file->south_path);
	load_texture(&textures->west, mlx, file->west_path);
	load_texture(&textures->east, mlx, file->east_path);
}

void	init_frame(t_image *frame, t_mlx *mlx, int width, int height)
{
	frame->width = width;
	frame->height = height;
	frame->mlx_image = mlx_new_image(mlx->context, width, height);
	if (!frame->mlx_image)
		gc_exit("Failed to create framebuffer");
	frame->data_addr = mlx_get_data_addr(frame->mlx_image,
			&frame->bits_per_pixel, &frame->line_len, &frame->endian);
	if (!frame->data_addr)
		gc_exit("Failed to access framebuffer");
}
