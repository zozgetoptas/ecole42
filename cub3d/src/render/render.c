/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/26 15:51:19 by ztoptas           #+#    #+#             */
/*   Updated: 2026/09/02 12:28:12 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	paint_background(t_engine *engine)
{
	int	x;
	int	y;
	int	color;

	y = 0;
	while (y < VIEW_HEIGHT)
	{
		color = engine->scene.color[CEILING_COLOR];
		if (y >= VIEW_HEIGHT / 2)
			color = engine->scene.color[FLOOR_COLOR];
		x = 0;
		while (x < VIEW_WIDTH)
		{
			image_put_pixel(&engine->frame, x, y, color);
			x++;
		}
		y++;
	}
}

void	render_frame(t_engine *engine)
{
	t_beam	beam;
	int		column;

	paint_background(engine);
	column = 0;
	while (column < VIEW_WIDTH)
	{
		beam_prepare(engine, &beam, column);
		beam_set_steps(engine, &beam);
		beam_walk(engine, &beam);
		beam_finish(engine, &beam);
		draw_wall_column(engine, &beam, column);
		column++;
	}
	draw_feature_overlay(engine);
	mlx_put_image_to_window(engine->mlx, engine->window,
		engine->frame.handle, 0, 0);
}

int	render_expose(t_engine *engine)
{
	mlx_put_image_to_window(engine->mlx, engine->window,
		engine->frame.handle, 0, 0);
	return (0);
}
