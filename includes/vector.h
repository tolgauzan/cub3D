/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   vector.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tuzan <tuzan@student.42kocaeli.com.tr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/20 14:38:54 by tuzan             #+#    #+#             */
/*   Updated: 2025/11/20 14:38:54 by tuzan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef VECTOR_H
# define VECTOR_H

# include "s_vector.h"

t_vec2d	vec2d_add(t_vec2d a, t_vec2d b);
t_vec2d	vec2d_sub(t_vec2d a, t_vec2d b);
t_vec2d	vec2d_perp(t_vec2d a);
t_vec2d	vec2d_scale(t_vec2d a, double scale);
t_vec2d	vec2d_rotate(t_vec2d a, double angle);

#endif
