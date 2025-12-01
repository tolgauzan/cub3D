/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gc.h                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tuzan <tuzan@student.42kocaeli.com.tr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/16 11:49:38 by tuzan             #+#    #+#             */
/*   Updated: 2025/11/16 11:49:38 by tuzan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GC_H
# define GC_H

# include <stdlib.h>

typedef struct s_gc_node
{
	void				*ptr;
	struct s_gc_node	*next;
}	t_gc_node;

typedef struct s_gc_state
{
	t_gc_node	*head;
	void		(*func_callback)(void *);
	void		*func_arg;
	int			fd;
}	t_gc_state;

t_gc_state	*gc_get_state(void);
void		*gc_register(void *ptr);
void		*gc_malloc(size_t size);
void		gc_free(void *ptr);
void		gc_free_all(void);
void		gc_register_exit_callback(void (*callback)(void *), void *arg);
void		gc_unregister_exit_callback(void);
void		gc_exit(char *err);
void		gc_close_fd(void);
int			gc_open_fd(char *path);

#endif
