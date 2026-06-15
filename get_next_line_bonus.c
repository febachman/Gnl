/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fbachman <fbachman@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/11 08:27:25 by fbachman          #+#    #+#             */
/*   Updated: 2026/06/15 14:15:32 by fbachman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static t_fd_list	*ft_get_node(t_fd_list **head, int fd);
static char			*ft_read_to_stash(int fd, char *stash, char *backup);
static void			ft_remove(t_fd_list **head, int fd);
static char			*ft_extract_line(char **stash);

char	*get_next_line(int fd)
{
	static t_fd_list	*fd_list;
	t_fd_list			*fd_node;
	char				*line;
	char				*backup;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	fd_node = ft_get_node(&fd_list, fd);
	if (!fd_node)
		return (NULL);
	backup = "";
	fd_node->stash = ft_read_to_stash(fd, fd_node->stash, backup);
	if (!fd_node->stash || !*fd_node->stash)
	{
		ft_remove(&fd_list, fd);
		return (NULL);
	}
	line = ft_extract_line(&fd_node->stash);
	if (!line)
		ft_remove(&fd_list, fd);
	return (line);
}

static t_fd_list	*ft_get_node(t_fd_list **head, int fd)
{
	t_fd_list	*node;

	node = *head;
	while (node)
	{
		if (node->fd == fd)
			return (node);
		node = node->next;
	}
	node = malloc(sizeof(t_fd_list));
	if (!node)
		return (NULL);
	node->fd = fd;
	node->stash = NULL;
	node->next = *head;
	*head = node;
	return (node);
}

static char	*ft_read_to_stash(int fd, char *stash, char *backup)
{
	ssize_t		size;
	char		*buffer;

	buffer = malloc(BUFFER_SIZE + 1);
	if (!buffer)
		return (NULL);
	size = 1;
	while (size > 0)
	{
		size = read(fd, buffer, BUFFER_SIZE);
		if (size < 0)
		{
			free(buffer);
			free(stash);
			return (NULL);
		}
		buffer[size] = '\0';
		backup = stash;
		stash = ft_strjoin(backup, buffer);
		free(backup);
		if (ft_strchr(buffer, '\n'))
			break ;
	}
	free(buffer);
	return (stash);
}

static void	ft_remove(t_fd_list **head, int fd)
{
	t_fd_list	*previous;
	t_fd_list	*node;

	previous = NULL;
	node = *head;
	while (node)
	{
		if (node->fd == fd)
		{
			if (previous)
				previous->next = node->next;
			else
				*head = node->next;
			free(node->stash);
			free(node);
			return ;
		}
		previous = node;
		node = node->next;
	}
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
