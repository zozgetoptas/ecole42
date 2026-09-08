/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   color_parse.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/26 15:49:09 by ztoptas           #+#    #+#             */
/*   Updated: 2026/09/02 12:24:40 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	read_channel(char **cursor, int *value)
{
	char	*text;

	text = ft_skip_space(*cursor);
	if (*text < '0' || *text > '9')
		return (0);
	*value = 0;
	while (*text >= '0' && *text <= '9')
	{
		*value = (*value * 10) + (*text - '0');
		if (*value > 255)
			return (0);
		text++;
	}
	*cursor = text;
	return (1);
}

static int	read_rgb(char *text, int *rgb)
{
	char	*cursor;
	int		index;

	cursor = text;
	index = 0;
	while (index < 3)
	{
		if (!read_channel(&cursor, &rgb[index]))
			return (0);
		cursor = ft_skip_space(cursor);
		if (index < 2 && *cursor != ',')
			return (0);
		if (index < 2)
			cursor++;
		index++;
	}
	return (*ft_skip_space(cursor) == '\0');
}

int	parse_color(t_parser *parser, int slot, char *text)
{
	int	rgb[3];

	if (parser->engine->scene.color_ready[slot])
	{
		parser->engine->error = "duplicate color element";
		return (0);
	}
	if (!read_rgb(text, rgb))
	{
		parser->engine->error = "RGB needs three values from 0 to 255";
		return (0);
	}
	parser->engine->scene.color[slot] = rgb[0] << 16;
	parser->engine->scene.color[slot] |= rgb[1] << 8;
	parser->engine->scene.color[slot] |= rgb[2];
	parser->engine->scene.color_ready[slot] = 1;
	return (1);
}
