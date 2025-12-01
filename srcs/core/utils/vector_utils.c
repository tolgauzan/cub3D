/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   vector_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tuzan <tuzan@student.42kocaeli.com.tr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/20 14:41:47 by tuzan             #+#    #+#             */
/*   Updated: 2025/11/20 14:41:47 by tuzan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "vector.h"
#include <math.h>

t_vec2d	vec2d_add(t_vec2d a, t_vec2d b)
{
	t_vec2d	v;

	v.x = a.x + b.x;
	v.y = a.y + b.y;
	return (v);
}

t_vec2d	vec2d_sub(t_vec2d a, t_vec2d b)
{
	t_vec2d	v;

	v.x = a.x - b.x;
	v.y = a.y - b.y;
	return (v);
}

t_vec2d	vec2d_scale(t_vec2d a, double scale)
{
	t_vec2d	v;

	v.x = a.x * scale;
	v.y = a.y * scale;
	return (v);
}

t_vec2d	vec2d_perp(t_vec2d a)
{
	t_vec2d	v;

	v.x = -a.y;
	v.y = a.x;
	return (v);
}

t_vec2d	vec2d_rotate(t_vec2d a, double angle)
{
	t_vec2d	v;

	v.x = a.x * cos(angle) - a.y * sin(angle);
	v.y = a.x * sin(angle) + a.y * cos(angle);
	return (v);
}
