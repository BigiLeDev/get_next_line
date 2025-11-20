/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tdhenain <tdhenain@student.42belgium.be    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/17 15:42:22 by tdhenain          #+#    #+#             */
/*   Updated: 2025/11/17 15:42:22 by tdhenain         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*set_tmp(char *tmp, char *buffer)
{
	char	*keep;

	keep = NULL;
	if (tmp)
	{
		keep = ft_strdup(tmp);
		free(tmp);
		tmp = ft_strjoin(keep, buffer);
		free(keep);
	}
	else if (!tmp)
		tmp = ft_strdup(buffer);
	return (tmp);
}

void	set_new_temp(char **tmp)
{
	char	*tmp2;

	tmp2 = ft_strdup(ft_strchr(*tmp, '\n') + 1);
	free(*tmp);
	*tmp = tmp2;
}

void	ft_free(char **tmp, char **buffer)
{
	free(*tmp);
	*tmp = NULL;
	free(*buffer);
	*buffer = NULL;
}

char	*set_line(char **tmp, char **buffer, ssize_t readed)
{
	char	*line;

	line = NULL;
	if (*tmp && **tmp && readed == 0)
	{
		line = ft_strdup(*tmp);
		ft_free(tmp, buffer);
		return (line);
	}
	if (*tmp && ft_strchr(*tmp, '\n') != 0)
	{
		line = ft_substr(*tmp, 0, (ft_strlen(*tmp)
					- ft_strlen(ft_strchr(*tmp, '\n'))) + 1);
		set_new_temp(tmp);
		return (line);
	}
	ft_free(tmp, buffer);
	return (NULL);
}

char	*get_next_line(int fd)
{
	static char	*tmp;
	char		*buffer;
	ssize_t		readed;

	buffer = NULL;
	readed = 1;
	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	while (readed != 0)
	{
		if (tmp && ft_strchr(tmp, '\n') != 0)
			return (set_line(&tmp, &buffer, readed));
		buffer = malloc(BUFFER_SIZE + 1);
		if (!buffer)
			return (NULL);
		readed = read(fd, buffer, BUFFER_SIZE);
		if (readed <= 0)
			break ;
		buffer[readed] = '\0';
		tmp = set_tmp(tmp, buffer);
		free(buffer);
		buffer = NULL;
	}
	return (set_line(&tmp, &buffer, readed));
}
/*#include <stdio.h>
int	main(void)
{
	char	*test;
	int fd = open("test.txt", O_RDONLY);
	test = get_next_line(fd);
	while (test)
	{
		printf("%s", test);
		test = get_next_line(fd);
	}
}*/