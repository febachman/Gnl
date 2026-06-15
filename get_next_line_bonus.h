/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.h                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fbachman <fbachman@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/11 08:26:45 by fbachman          #+#    #+#             */
/*   Updated: 2026/06/15 14:14:29 by fbachman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_BONUS_H
# define GET_NEXT_LINE_BONUS_H

# include <unistd.h>
# include <stdlib.h>

//buffer
# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

//linked list
typedef struct s_fd_list
{
	int					fd;
	char				*stash;
	struct s_fd_list	*next;
}					t_fd_list;

//main file
char	*get_next_line(int fd);

//utils
size_t	ft_strlen(const char *s);
char	*ft_strdup(const char *s);
char	*ft_strjoin(char const *s1, char const *s2);
char	*ft_strchr(const char *s, int c);
char	*ft_substr(char const *s, unsigned int start, size_t len);

#endif