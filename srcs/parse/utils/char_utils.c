/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   char_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tuzan <tuzan@student.42kocaeli.com.tr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/16 13:35:38 by tuzan             #+#    #+#             */
/*   Updated: 2025/11/16 13:35:38 by tuzan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

int	is_space(char ch)
{
	return (ch == ' ');
}

int	is_empty_str(char *str)
{
	return (!str || !*str);
}

int	is_player_char(char ch)
{
	return (ch == 'N' || ch == 'S' || ch == 'E' || ch == 'W');
}

int	is_floor_char(char ch)
{
	return (ch == '0');
}

int	is_map_char(char ch)
{
	return (ch == '1'
		|| is_space(ch)
		|| is_floor_char(ch)
		|| is_player_char(ch));
}
