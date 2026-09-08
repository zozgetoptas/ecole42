/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_build.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/26 15:50:06 by ztoptas           #+#    #+#             */
/*   Updated: 2026/09/02 12:26:00 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include <stdlib.h>

static int	measure_map(t_parser *parser)
{
	size_t	length;
	int		row;

	parser->engine->scene.height = parser->lines.count - parser->map_start;
	row = parser->map_start;
	while (row < parser->lines.count)
	{
		if (*ft_skip_space(parser->lines.values[row]) == '\0')
		{
			parser->engine->error = "empty line inside the map";
			return (0);
		}
		length = ft_strlen(parser->lines.values[row]);
		if (length > 2147483646)
		{
			parser->engine->error = "map row is too wide";
			return (0);
		}
		if ((int)length > parser->engine->scene.width)
			parser->engine->scene.width = (int)length;
		row++;
	}
	return (parser->engine->scene.width > 0);
}

static char	*new_map_row(int width)
{
	char	*row;
	int		column;

	row = malloc((size_t)width + 1);
	if (!row)
		return (NULL);
	column = 0;
	while (column < width)
	{
		row[column] = ' ';
		column++;
	}
	row[column] = '\0';
	return (row);
}

static int	allocate_map(t_parser *parser)
{
	t_scene	*scene;
	int		row;

	scene = &parser->engine->scene;
	scene->grid = malloc(sizeof(char *) * (scene->height + 1));
	if (!scene->grid)
		return (0);
	ft_bzero(scene->grid, sizeof(char *) * (scene->height + 1));
	row = 0;
	while (row < scene->height)
	{
		scene->grid[row] = new_map_row(scene->width);
		if (!scene->grid[row])
			return (0);
		row++;
	}
	return (1);
}

static int	copy_map_row(t_parser *parser, int row)
{
	char	*source;
	char	value;
	int		column;

	source = parser->lines.values[parser->map_start + row];
	column = 0;
	while (source[column])
	{
		value = source[column];
		if (!map_symbol(value))
		{
			parser->engine->error = "map contains an invalid character";
			return (0);
		}
		if (value == 'N' || value == 'S' || value == 'E' || value == 'W')
		{
			parser->players++;
			camera_place(&parser->engine->camera, column, row, value);
			value = '0';
		}
		parser->engine->scene.grid[row][column] = value;
		column++;
	}
	return (1);
}

int	map_build(t_parser *parser)
{
	int	row;

	if (!measure_map(parser))
		return (0);
	if (!allocate_map(parser))
	{
		parser->engine->error = "map allocation failed";
		return (0);
	}
	row = 0;
	while (row < parser->engine->scene.height)
	{
		if (!copy_map_row(parser, row))
			return (0);
		row++;
	}
	if (parser->players != 1)
	{
		parser->engine->error = "map must contain exactly one player";
		return (0);
	}
	return (1);
}
