/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gc_alloc.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tuzan <tuzan@student.42kocaeli.com.tr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/16 13:28:01 by tuzan             #+#    #+#             */
/*   Updated: 2025/11/16 13:28:01 by tuzan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "gc.h"

t_gc_state	*gc_get_state(void)
{
	static t_gc_state	state = {NULL, NULL, NULL, -1};

	return (&state);
}

void	*gc_register(void *ptr)
{
	t_gc_state	*state;
	t_gc_node	*node;

	state = gc_get_state();
	if (!ptr)
		gc_exit("Memory allocation failed");
	node = malloc(sizeof(t_gc_node));
	if (!node)
	{
		free(ptr);
		gc_exit("Memory allocation failed");
	}
	node->ptr = ptr;
	node->next = state->head;
	state->head = node;
	return (ptr);
}

void	*gc_malloc(size_t size)
{
	return (gc_register(malloc(size)));
}

void	gc_free(void *ptr)
{
	t_gc_state	*state;
	t_gc_node	*node;
	t_gc_node	*prev;

	state = gc_get_state();
	if (!ptr || !state->head)
		return ;
	node = state->head;
	prev = NULL;
	while (node)
	{
		if (node->ptr == ptr)
		{
			if (prev)
				prev->next = node->next;
			else
				state->head = node->next;
			free(node->ptr);
			free(node);
			return ;
		}
		prev = node;
		node = node->next;
	}
}

void	gc_free_all(void)
{
	t_gc_state	*state;
	t_gc_node	*node;
	t_gc_node	*next;

	state = gc_get_state();
	node = state->head;
	while (node)
	{
		next = node->next;
		free(node->ptr);
		free(node);
		node = next;
	}
	state->head = NULL;
}
