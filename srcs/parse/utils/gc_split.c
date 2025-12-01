/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gc_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tuzan <tuzan@student.42kocaeli.com.tr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/16 13:51:07 by tuzan             #+#    #+#             */
/*   Updated: 2025/11/16 13:51:07 by tuzan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "gc.h"
#include "libft.h"

void	gc_free_split(char **split)
{
	size_t	i;

	i = 0;
	while (split[i])
	{
		gc_free(split[i]);
		split[i] = NULL;
		i++;
	}
	gc_free(split);
	split = NULL;
}

static size_t	gc_wordlen(char const *str, char ch)
{
	size_t	len;

	len = 0;
	while (*str && *str != ch)
	{
		len++;
		str++;
	}
	return (len);
}

static size_t	gc_wordcount(char const *str, char ch)
{
	size_t	count;

	count = 0;
	while (*str)
	{
		if (*str == ch)
			str++;
		else
		{
			str += gc_wordlen(str, ch);
			count++;
		}
	}
	return (count);
}

char	**gc_split(char const *str, char ch)
{
	char	**split;
	size_t	i;

	if (!str)
		return (NULL);
	split = (char **)gc_malloc((gc_wordcount(str, ch) + 1) * sizeof(char *));
	i = 0;
	while (*str)
	{
		if (*str == ch)
			str++;
		else
		{
			split[i] = gc_register(ft_substr(str, 0, gc_wordlen(str, ch)));
			str += gc_wordlen(str, ch);
			i++;
		}
	}
	split[i] = NULL;
	return (split);
}
