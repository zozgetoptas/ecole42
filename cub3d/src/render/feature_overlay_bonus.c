/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   feature_overlay_bonus.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/26 15:50:56 by ztoptas           #+#    #+#             */
/*   Updated: 2026/09/02 12:27:28 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

static void	paint_rect(t_image *image, t_bonus_rect rect, int color)
{
	int	x;
	int	y;

	y = rect.y;
	while (y < rect.y + rect.height)
	{
		x = rect.x;
		while (x < rect.x + rect.width)
		{
			image_put_pixel(image, x, y, color);
			x++;
		}
		y++;
	}
}

static int	radar_color(char cell)
{
	if (cell == '1')
		return (0xC56C4E);
	if (cell == '0')
		return (0x293640);
	return (0x0E161F);
}

static void	draw_radar_cells(t_engine *engine)
{
	t_bonus_rect	tile;
	int				column;
	int				row;

	tile.width = RADAR_CELL - 1;
	tile.height = RADAR_CELL - 1;
	row = 0;
	while (row < RADAR_SPAN)
	{
		column = 0;
		while (column < RADAR_SPAN)
		{
			tile.x = RADAR_LEFT + 4 + column * RADAR_CELL;
			tile.y = RADAR_TOP + 4 + row * RADAR_CELL;
			paint_rect(&engine->frame, tile, radar_color(map_at(&engine->scene,
						(int)engine->camera.pos_x + column - RADAR_RADIUS,
						(int)engine->camera.pos_y + row - RADAR_RADIUS)));
			column++;
		}
		row++;
	}
}

static void	draw_radar_cursor(t_engine *engine)
{
	t_bonus_rect	player;
	int				center_x;
	int				center_y;
	int				step;

	center_x = RADAR_LEFT + 4 + RADAR_RADIUS * RADAR_CELL + 4;
	center_y = RADAR_TOP + 4 + RADAR_RADIUS * RADAR_CELL + 4;
	step = 0;
	while (step < 19)
	{
		image_put_pixel(&engine->frame, center_x
			+ engine->camera.dir_x * step, center_y
			+ engine->camera.dir_y * step, 0x4FD1C5);
		step++;
	}
	player = (t_bonus_rect){center_x - 2, center_y - 2, 5, 5};
	paint_rect(&engine->frame, player, 0xF2D264);
}

void	draw_feature_overlay(t_engine *engine)
{
	t_bonus_rect	shadow;
	t_bonus_rect	panel;

	shadow = (t_bonus_rect){RADAR_LEFT + 4, RADAR_TOP + 5, 98, 98};
	panel = (t_bonus_rect){RADAR_LEFT, RADAR_TOP, 98, 98};
	paint_rect(&engine->frame, shadow, 0x05090D);
	paint_rect(&engine->frame, panel, 0x081018);
	draw_radar_cells(engine);
	draw_radar_cursor(engine);
}
