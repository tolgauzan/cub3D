/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gc_fd.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tuzan <tuzan@student.42kocaeli.com.tr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/16 13:28:15 by tuzan             #+#    #+#             */
/*   Updated: 2025/11/16 13:28:15 by tuzan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "gc.h"
#include <unistd.h>
#include <fcntl.h>

static void	gc_close_fd_callback(void *arg)
{
	(void)arg;
	gc_close_fd();
}

void	gc_close_fd(void)
{
	t_gc_state	*state;
	int			fd_to_close;

	state = gc_get_state();
	if (state->fd >= 0)
	{
		fd_to_close = state->fd;
		state->fd = -1;
		gc_unregister_exit_callback();
		if (close(fd_to_close) == -1)
			gc_exit("Failed to close file");
	}
}

int	gc_open_fd(char *path)
{
	t_gc_state	*state;

	state = gc_get_state();
	if (state->fd >= 0)
		gc_exit("File descriptor already open");
	state->fd = open(path, O_RDONLY);
	if (state->fd == -1)
		gc_exit("Failed to open file");
	gc_register_exit_callback(gc_close_fd_callback, NULL);
	return (state->fd);
}
