/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   event_callbacks.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tuzan <tuzan@student.42kocaeli.com.tr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/20 15:33:37 by tuzan             #+#    #+#             */
/*   Updated: 2025/11/20 15:33:37 by tuzan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "game.h"
#include "render.h"
#include "gc.h"
#include "mlx.h"
#include <X11/keysym.h>
#include <X11/X.h>

static int	exit_callback(void *param)
{
	(void)param;
	gc_exit(NULL);
	return (0);
}

static int	key_press_callback(int key_code, void *param)
{
	t_game	*game;

	(void)key_code;
	game = (t_game *)param;
	if (key_code == XK_Escape)
		gc_exit(NULL);
	if (key_code == XK_w || key_code == XK_W)
		game->keys.w = 1;
	if (key_code == XK_a || key_code == XK_A)
		game->keys.a = 1;
	if (key_code == XK_s || key_code == XK_S)
		game->keys.s = 1;
	if (key_code == XK_d || key_code == XK_D)
		game->keys.d = 1;
	if (key_code == XK_Left)
		game->keys.left = 1;
	if (key_code == XK_Right)
		game->keys.right = 1;
	return (0);
}

static int	key_release_callback(int key_code, void *param)
{
	t_game	*game;

	game = (t_game *)param;
	if (key_code == XK_w || key_code == XK_W)
		game->keys.w = 0;
	if (key_code == XK_a || key_code == XK_A)
		game->keys.a = 0;
	if (key_code == XK_s || key_code == XK_S)
		game->keys.s = 0;
	if (key_code == XK_d || key_code == XK_D)
		game->keys.d = 0;
	if (key_code == XK_Left)
		game->keys.left = 0;
	if (key_code == XK_Right)
		game->keys.right = 0;
	return (0);
}

static int	game_loop_callback(void *param)
{
	t_game	*game;

	game = (t_game *)param;
	update_time(game);
	move_player(game);
	render_frame(game);
	sync_frame(game);
	display_frame(game);
	return (0);
}

void	start_game(t_game *game)
{
	void	*mlx;
	void	*window;

	mlx = game->mlx.context;
	window = game->mlx.window;
	mlx_hook(window, KeyPress, KeyPressMask, key_press_callback, game);
	mlx_hook(window, KeyRelease, KeyReleaseMask, key_release_callback, game);
	mlx_hook(window, DestroyNotify, StructureNotifyMask, exit_callback, game);
	mlx_loop_hook(mlx, game_loop_callback, game);
	mlx_loop(mlx);
}
