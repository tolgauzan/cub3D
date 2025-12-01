/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   s_image.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tuzan <tuzan@student.42kocaeli.com.tr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/19 15:37:23 by tuzan             #+#    #+#             */
/*   Updated: 2025/11/19 15:37:23 by tuzan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef S_IMAGE_H
# define S_IMAGE_H

typedef struct s_image
{
	void	*mlx_image;
	char	*data_addr;
	int		bits_per_pixel;
	int		line_len;
	int		endian;
	int		width;
	int		height;
}	t_image;

#endif
