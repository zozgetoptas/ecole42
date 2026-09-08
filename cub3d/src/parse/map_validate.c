/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_validate.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/26 15:50:17 by ztoptas           #+#    #+#             */
/*   Updated: 2026/09/02 12:26:17 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

char	map_at(const t_scene *scene, int x, int y)
{
	if (x < 0 || y < 0 || x >= scene->width || y >= scene->height)
		return (' ');
	return (scene->grid[y][x]);
}

static int	cell_is_closed(const t_scene *scene, int x, int y)
{
	return (map_at(scene, x - 1, y) != ' '
		&& map_at(scene, x + 1, y) != ' '
		&& map_at(scene, x, y - 1) != ' '
		&& map_at(scene, x, y + 1) != ' ');
}

int	map_validate(t_parser *parser)
{
	t_scene	*scene;
	int		x;
	int		y;

	scene = &parser->engine->scene;
	y = 0;
	while (y < scene->height)
	{
		x = 0;
		while (x < scene->width)
		{
			if (scene->grid[y][x] == '0' && !cell_is_closed(scene, x, y))
			{
				parser->engine->error = "map is not enclosed by walls";
				return (0);
			}
			x++;
		}
		y++;
	}
	return (1);
}
