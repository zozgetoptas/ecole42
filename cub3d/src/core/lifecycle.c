/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lifecycle.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/26 15:47:57 by ztoptas           #+#    #+#             */
/*   Updated: 2026/09/02 12:22:42 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include <stdlib.h>

void	engine_reset(t_engine *engine)
{
	ft_bzero(engine, sizeof(t_engine));
}

void	scene_release(t_scene *scene)
{
	int	index;

	index = 0;
	while (index < 4)
	{
		free(scene->texture_path[index]);
		scene->texture_path[index] = NULL;
		index++;
	}
	free_string_array(scene->grid, scene->height);
	scene->grid = NULL;
	scene->height = 0;
	scene->width = 0;
}

void	graphics_release(t_engine *engine)
{
	int	index;

	if (engine->mlx)
		mlx_do_key_autorepeaton(engine->mlx);
	index = 0;
	while (engine->mlx && index < 4)
	{
		if (engine->wall[index].handle)
			mlx_destroy_image(engine->mlx, engine->wall[index].handle);
		index++;
	}
	if (engine->mlx && engine->frame.handle)
		mlx_destroy_image(engine->mlx, engine->frame.handle);
	if (engine->mlx && engine->window)
		mlx_destroy_window(engine->mlx, engine->window);
	if (engine->mlx)
		mlx_destroy_display(engine->mlx);
	free(engine->mlx);
	engine->mlx = NULL;
}

void	engine_release(t_engine *engine)
{
	graphics_release(engine);
	scene_release(&engine->scene);
}

int	engine_fail(t_engine *engine, const char *message)
{
	engine_release(engine);
	return (print_error(message));
}
