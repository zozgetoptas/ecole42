/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   document_read.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/26 15:49:52 by ztoptas           #+#    #+#             */
/*   Updated: 2026/09/02 12:25:31 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include <fcntl.h>
#include <unistd.h>

static int	read_all(t_parser *parser, int fd, t_blob *blob)
{
	char	buffer[4096];
	ssize_t	count;

	count = read(fd, buffer, sizeof(buffer));
	while (count > 0)
	{
		if (!blob_append(blob, buffer, (size_t)count))
		{
			parser->engine->error = "scene is binary or too large";
			return (0);
		}
		count = read(fd, buffer, sizeof(buffer));
	}
	if (count < 0)
		parser->engine->error = "could not read the scene file";
	return (count >= 0);
}

int	document_load(t_parser *parser, const char *path)
{
	t_blob	blob;
	int		fd;
	int		valid;

	blob_reset(&blob);
	fd = open(path, O_RDONLY);
	if (fd < 0)
	{
		parser->engine->error = "could not open the scene file";
		return (0);
	}
	valid = read_all(parser, fd, &blob);
	if (close(fd) < 0 && valid)
	{
		parser->engine->error = "could not close the scene file";
		valid = 0;
	}
	if (valid && blob.length == 0)
		parser->engine->error = "scene file is empty";
	if (valid && blob.length > 0)
		valid = lines_from_blob(parser, &blob);
	blob_release(&blob);
	return (valid && parser->lines.count > 0);
}
