/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gc_gnl.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tuzan <tuzan@student.42kocaeli.com.tr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/16 13:51:03 by tuzan             #+#    #+#             */
/*   Updated: 2025/11/16 13:51:03 by tuzan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "gc.h"
#include "libft.h"
#include <unistd.h>

static char	*extract_last_line(char **buff)
{
	char	*line;
	size_t	len;

	len = ft_strlen(*buff);
	line = gc_malloc(len + 1);
	ft_memcpy(line, *buff, len);
	line[len] = '\0';
	gc_free(*buff);
	*buff = NULL;
	return (line);
}

static char	*extract_line(char **buff)
{
	char	*newline;
	char	*line;
	char	*rest;
	size_t	len;

	if (!buff || !*buff)
		return (NULL);
	newline = ft_strchr(*buff, '\n');
	if (newline)
	{
		len = newline - *buff + 1;
		line = gc_malloc(len + 1);
		ft_memcpy(line, *buff, len);
		line[len] = '\0';
		rest = gc_register(ft_strdup(newline + 1));
		gc_free(*buff);
		*buff = rest;
		return (line);
	}
	return (extract_last_line(buff));
}

static char	*gnl_join(char *s1, char *s2)
{
	char	*res;
	size_t	len1;
	size_t	len2;

	len1 = 0;
	len2 = 0;
	if (s1)
		len1 = ft_strlen(s1);
	if (s2)
		len2 = ft_strlen(s2);
	res = gc_malloc(len1 + len2 + 1);
	if (s1)
		ft_memcpy(res, s1, len1);
	if (s2)
		ft_memcpy(res + len1, s2, len2);
	res[len1 + len2] = '\0';
	if (s1)
		gc_free(s1);
	return (res);
}

char	*gc_gnl(int fd)
{
	static char	*buff = NULL;
	char		temp[1024];
	ssize_t		bytes;

	while (!buff || !ft_strchr(buff, '\n'))
	{
		bytes = read(fd, temp, sizeof(temp));
		if (bytes <= 0)
		{
			if (bytes == -1)
				gc_exit("Failed to read file");
			break ;
		}
		temp[bytes] = '\0';
		buff = gnl_join(buff, temp);
	}
	return (extract_line(&buff));
}
