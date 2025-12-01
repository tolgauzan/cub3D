/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tuzan <tuzan@student.42kocaeli.com.tr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/20 13:32:34 by tuzan             #+#    #+#             */
/*   Updated: 2025/11/20 13:32:34 by tuzan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "game.h"
#include <sys/time.h>
#include <stddef.h>

long	get_time_us(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return ((tv.tv_sec * 1000000L) + tv.tv_usec);
}

void	update_time(t_game *game)
{
	long	now;

	now = get_time_us();
	game->time.delta_time_us = (now - game->time.last_frame_start_us);
	game->time.last_frame_start_us = now;
}

void	sync_frame(t_game *game)
{
	long	frame_time;

	while (1)
	{
		frame_time = get_time_us() - game->time.last_frame_start_us;
		if (frame_time >= game->time.fps_target_us)
			break ;
	}
}

double	get_delta_time_sec(t_game *game)
{
	return (game->time.delta_time_us / 1e6);
}
