/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: imel-hac <imel-hac@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/17 17:46:11 by imel-hac          #+#    #+#             */
/*   Updated: 2026/11/17 17:46:16 by imel-hac         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

size_t	ft_contains_new_line(const char *stash)
{
	if (!stash)
		return (0);
	while (*stash)
	{
		if (*stash == '\n')
			return (1);
		stash++;
	}
	return (0);
}

char	*ft_read_and_stash(char *stash, int fd)
{
	char	*buffer;
	char	*tmp;
	int		i;

	i = 1;
	while (i && !ft_contains_new_line(stash))
	{
		buffer = malloc(((size_t)BUFFER_SIZE + 1) * sizeof(char));
		if (!buffer)
			return (NULL);
		i = read(fd, buffer, BUFFER_SIZE);
		if (i == -1)
			return (ft_free(&buffer));
		buffer[i] = '\0';
		tmp = ft_strjoin(stash, buffer);
		free(buffer);
		if (!tmp)
			return (ft_free(&stash));
		free(stash);
		stash = tmp;
	}
	return (stash);
}

char	*ft_get_line(char *stash)
{
	char	*line;
	char	*start;
	size_t	len;

	if (!stash || !stash[0])
		return (NULL);
	len = 0;
	while (stash[len] != '\n' && stash[len])
		len++;
	if (stash[len] == '\n')
		len++;
	line = malloc((len + 1) * sizeof(char));
	if (!line)
		return (ft_free(&stash));
	start = line;
	while (*stash != '\n' && *stash)
		*line++ = *stash++;
	if (*stash == '\n')
		*line++ = '\n';
	*line = '\0';
	return (start);
}

char	*ft_extract_line(const char *stash)
{
	size_t	i;

	i = 0;
	while (stash[i] != '\n' && stash[i])
		i++;
	if (stash[i] == '\n')
		i++;
	return (ft_strdup(&stash[i]));
}

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*tmp;
	char		*line;

	if (BUFFER_SIZE <= 0 || fd < 0)
		return (ft_free(&stash));
	stash = ft_read_and_stash(stash, fd);
	if (!stash)
		return (ft_free(&stash));
	line = ft_get_line(stash);
	if (!line)
		return (ft_free(&stash));
	tmp = ft_extract_line(stash);
	free(stash);
	stash = tmp;
	if (!stash)
		return (ft_free(&line));
	return (line);
}
