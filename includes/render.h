/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tuzan <tuzan@student.42kocaeli.com.tr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/24 17:17:49 by tuzan             #+#    #+#             */
/*   Updated: 2025/11/24 17:17:49 by tuzan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RENDER_H
# define RENDER_H

# include "s_game.h"
# include "s_render.h"

void	render_frame(t_game *game);
void	cast_ray(t_game *game, t_ray *ray, int x);
void	texture_mapping(t_game *game, t_ray *ray, t_draw *draw);
void	put_pixel(t_image *img, int x, int y, t_rgb color);
void	put_pixel_texture(t_game *game, int x, int y, t_draw *draw);
void	display_frame(t_game *game);

#endif
