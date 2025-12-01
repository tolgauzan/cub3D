/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_game.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tuzan <tuzan@student.42kocaeli.com.tr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/19 18:30:27 by tuzan             #+#    #+#             */
/*   Updated: 2025/11/19 18:30:27 by tuzan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "game.h"
#include "libft.h"
#include "gc.h"
#include "mlx.h"

static void	validate_game_settings(void)
{
	if (SCREEN_W < 640 || SCREEN_H < 480)
		gc_exit("Screen resolution is too low (Min: 640x480)");
	if (SCREEN_W > 1920 || SCREEN_H > 1080)
		gc_exit("Screen resolution is too high (Max: 1920x1080)");
	if (MOVE_SPEED < 1.2 || MOVE_SPEED > 4.2)
		gc_exit("Invalid player speed (Must be >= 1.2 and <= 4.2)");
	if (ROT_SPEED_DEG < 80.0 || ROT_SPEED_DEG > 260.0)
		gc_exit("Invalid rotation speed (Must be >= 80 and <= 260)");
	if (COLLISION_PADDING < 0.2 || COLLISION_PADDING > 0.4)
		gc_exit("Invalid collision padding (Must be >= 0.2 and <= 0.4)");
	if (DEFAULT_FOV_DEG < 50.0 || DEFAULT_FOV_DEG > 110.0)
		gc_exit("Invalid Default FOV (Must be between 50 and 110)");
}

static void	destroy_mlx_resources_callback(void *arg)
{
	t_game	*game;

	game = (t_game *)arg;
	if (!game)
		return ;
	if (game->frame.mlx_image)
		mlx_destroy_image(game->mlx.context, game->frame.mlx_image);
	if (game->textures.north.mlx_image)
		mlx_destroy_image(game->mlx.context, game->textures.north.mlx_image);
	if (game->textures.south.mlx_image)
		mlx_destroy_image(game->mlx.context, game->textures.south.mlx_image);
	if (game->textures.west.mlx_image)
		mlx_destroy_image(game->mlx.context, game->textures.west.mlx_image);
	if (game->textures.east.mlx_image)
		mlx_destroy_image(game->mlx.context, game->textures.east.mlx_image);
	if (game->mlx.window)
		mlx_destroy_window(game->mlx.context, game->mlx.window);
	if (game->mlx.context)
	{
		mlx_destroy_display(game->mlx.context);
		free(game->mlx.context);
	}
}

static void	init_mlx_and_window(t_mlx *mlx)
{
	mlx->context = mlx_init();
	if (!mlx->context)
		gc_exit("MLX initialization failed");
	mlx->window = mlx_new_window(mlx->context, SCREEN_W, SCREEN_H, TITLE);
	if (!mlx->window)
		gc_exit("MLX window creation failed");
}

t_game	*init_game(t_file *file)
{
	t_game	*game;

	validate_game_settings();
	game = gc_register(ft_calloc(1, sizeof(t_game)));
	gc_register_exit_callback(destroy_mlx_resources_callback, game);
	init_mlx_and_window(&game->mlx);
	init_frame(&game->frame, &game->mlx, SCREEN_W, SCREEN_H);
	init_textures(&game->textures, &game->mlx, file);
	init_map(&game->map, file);
	init_colors(&game->colors, file);
	init_player(&game->player, file);
	init_time(&game->time);
	return (game);
}
