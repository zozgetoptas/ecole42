/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture_parse.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/26 15:50:23 by ztoptas           #+#    #+#             */
/*   Updated: 2026/09/02 12:26:29 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include <fcntl.h>
#include <stdlib.h>
#include <unistd.h>

static char	*copy_path(t_parser *parser, char *text)
{
	char	*start;
	char	*end;
	char	*path;

	start = ft_skip_space(text);
	if (*start == '\0')
	{
		parser->engine->error = "texture path is missing";
		return (NULL);
	}
	end = start;
	while (*end && !ft_is_space(*end))
		end++;
	if (*ft_skip_space(end) != '\0')
	{
		parser->engine->error = "texture path has extra information";
		return (NULL);
	}
	path = ft_strndup(start, end - start);
	if (!path)
		parser->engine->error = "texture path allocation failed";
	return (path);
}

static int	path_is_readable(t_parser *parser, const char *path)
{
	int	fd;

	fd = open(path, O_RDONLY);
	if (fd < 0)
	{
		parser->engine->error = "texture file could not be opened";
		return (0);
	}
	if (close(fd) < 0)
	{
		parser->engine->error = "texture file could not be closed";
		return (0);
	}
	return (1);
}

int	parse_texture(t_parser *parser, int slot, char *text)
{
	char	*path;

	if (parser->engine->scene.texture_path[slot])
	{
		parser->engine->error = "duplicate texture element";
		return (0);
	}
	path = copy_path(parser, text);
	if (!path)
		return (0);
	if (!path_is_readable(parser, path))
	{
		free(path);
		return (0);
	}
	parser->engine->scene.texture_path[slot] = path;
	return (1);
}
