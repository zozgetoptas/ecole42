/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   graphics.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/26 15:51:09 by ztoptas           #+#    #+#             */
/*   Updated: 2026/09/02 12:27:51 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	image_address(t_engine *engine, t_image *image)
{
	image->pixels = mlx_get_data_addr(image->handle,
			&image->bits_per_pixel, &image->line_size, &image->endian);
	if (!image->pixels || image->bits_per_pixel != 32)
	{
		engine->error = "MiniLibX returned an unsupported image format";
		return (0);
	}
	return (1);
}

int	image_create(t_engine *engine, t_image *image, int width, int height)
{
	image->handle = mlx_new_image(engine->mlx, width, height);
	if (!image->handle)
	{
		engine->error = "frame image creation failed";
		return (0);
	}
	image->width = width;
	image->height = height;
	return (image_address(engine, image));
}

int	texture_load(t_engine *engine, t_image *image, char *path)
{
	image->handle = mlx_xpm_file_to_image(engine->mlx, path,
			&image->width, &image->height);
	if (!image->handle || image->width < 1 || image->height < 1)
	{
		engine->error = "texture is not a valid XPM image";
		return (0);
	}
	return (image_address(engine, image));
}

static int	load_walls(t_engine *engine)
{
	int	index;

	index = 0;
	while (index < 4)
	{
		if (!texture_load(engine, &engine->wall[index],
				engine->scene.texture_path[index]))
			return (0);
		index++;
	}
	return (1);
}

int	graphics_start(t_engine *engine)
{
	engine->mlx = mlx_init();
	if (!engine->mlx)
	{
		engine->error = "MiniLibX could not connect to the display";
		return (0);
	}
	engine->window = mlx_new_window(engine->mlx, VIEW_WIDTH,
			VIEW_HEIGHT, "cub3D | Prism Archive");
	if (!engine->window)
	{
		engine->error = "MiniLibX window creation failed";
		return (0);
	}
	if (!image_create(engine, &engine->frame, VIEW_WIDTH, VIEW_HEIGHT))
		return (0);
	if (!load_walls(engine))
		return (0);
	mlx_do_key_autorepeatoff(engine->mlx);
	return (1);
}
