/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   str_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tuzan <tuzan@student.42kocaeli.com.tr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/16 13:35:35 by tuzan             #+#    #+#             */
/*   Updated: 2025/11/16 13:35:35 by tuzan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	str_count_char(char *str, char ch)
{
	int	i;
	int	count;

	if (!str)
		return (0);
	i = 0;
	count = 0;
	while (str[i])
	{
		if (str[i] == ch)
			count++;
		i++;
	}
	return (count);
}

int	str_equal(char *str1, char *str2)
{
	size_t	len_str1;

	if (!str1 || !str2)
		return (0);
	len_str1 = ft_strlen(str1);
	if (len_str1 != ft_strlen(str2))
		return (0);
	return (ft_strncmp(str1, str2, len_str1) == 0);
}

int	str_starts_with(char *str, char *prefix)
{
	size_t	len_prefix;

	if (!str || !prefix)
		return (0);
	len_prefix = ft_strlen(prefix);
	return (ft_strncmp(str, prefix, len_prefix) == 0);
}

int	str_ends_with(char *str, char *suffix)
{
	size_t	len_str;
	size_t	len_suffix;

	if (!str || !suffix)
		return (0);
	len_str = ft_strlen(str);
	len_suffix = ft_strlen(suffix);
	if (len_suffix > len_str)
		return (0);
	return (ft_strncmp(str + len_str - len_suffix, suffix, len_suffix) == 0);
}
