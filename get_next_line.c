/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fbachman <fbachman@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/08 09:17:27 by fbachman          #+#    #+#             */
/*   Updated: 2026/06/15 14:14:51 by fbachman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*ft_read_to_stash(int fd, char *stash, char *backup);
static char	*ft_extract_line(char **stash);

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*line;
	char		*backup;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	backup = "";
	stash = ft_read_to_stash(fd, stash, backup);
	if (!stash)
		return (NULL);
	if (*stash == '\0')
	{
		free(stash);
		stash = NULL;
		return (stash);
	}
	line = ft_extract_line(&stash);
	return (line);
}

static char	*ft_read_to_stash(int fd, char *stash, char *backup)
{
	ssize_t	size;
	char	*buffer;

	buffer = malloc (BUFFER_SIZE + 1);
	if (!buffer)
		return (NULL);
	size = read(fd, buffer, BUFFER_SIZE);
	while (size > 0)
	{
		buffer[size] = '\0';
		backup = stash;
		stash = ft_strjoin(backup, buffer);
		free(backup);
		if (ft_strchr(buffer, '\n'))
			break ;
		size = read(fd, buffer, BUFFER_SIZE);
	}
	free(buffer);
	if (size < 0)
	{
		free(stash);
		return (NULL);
	}
	return (stash);
}

static char	*ft_extract_line(char **stash)
{
	char	*line;
	char	*remainder;
	int		i;

	if (!*stash || !**stash)
		return (NULL);
	i = 0;
	while ((*stash)[i] && (*stash)[i] != '\n')
		i++;
	if ((*stash)[i] == '\n')
		i++;
	line = ft_substr(*stash, 0, i);
	if ((*stash)[i] != '\0')
	{
		remainder = ft_strdup(*stash + i);
		free(*stash);
		*stash = remainder;
	}
	else
	{
		free(*stash);
		*stash = NULL;
	}
	return (line);
}
