/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gc_exit.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tuzan <tuzan@student.42kocaeli.com.tr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/16 13:28:08 by tuzan             #+#    #+#             */
/*   Updated: 2025/11/16 13:28:08 by tuzan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "gc.h"
#include "error.h"

void	gc_register_exit_callback(void (*callback)(void *), void *arg)
{
	t_gc_state	*state;

	state = gc_get_state();
	if (!state->func_callback)
	{
		state->func_callback = callback;
		state->func_arg = arg;
	}
}

void	gc_unregister_exit_callback(void)
{
	t_gc_state	*state;

	state = gc_get_state();
	state->func_callback = NULL;
	state->func_arg = NULL;
}

void	gc_exit(char *err)
{
	t_gc_state	*state;
	int			exit_code;

	exit_code = 0;
	state = gc_get_state();
	if (err)
		exit_code = print_error(err);
	if (state->func_callback)
		state->func_callback(state->func_arg);
	gc_free_all();
	exit(exit_code);
}
