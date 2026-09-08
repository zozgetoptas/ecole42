/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   column.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/26 15:50:50 by ztoptas           #+#    #+#             */
/*   Updated: 2026/09/02 12:27:04 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	slice_prepare(t_beam *beam, t_slice *slice, t_image *texture)
{
	int	line_height;

	line_height = (int)(VIEW_HEIGHT / beam->distance);
	if (line_height < 1)
		line_height = 1;
	slice->top = -line_height / 2 + VIEW_HEIGHT / 2;
	slice->bottom = line_height / 2 + VIEW_HEIGHT / 2;
	if (slice->top < 0)
		slice->top = 0;
	if (slice->bottom >= VIEW_HEIGHT)
		slice->bottom = VIEW_HEIGHT - 1;
	slice->texture_x = (int)(beam->wall_x * texture->width);
	if (slice->texture_x >= texture->width)
		slice->texture_x = texture->width - 1;
	if ((beam->side == 0 && beam->dir_x < 0.0)
		|| (beam->side == 1 && beam->dir_y > 0.0))
		slice->texture_x = texture->width - slice->texture_x - 1;
	slice->texture_step = texture->height / (double)line_height;
	slice->texture_pos = (slice->top - VIEW_HEIGHT / 2
			+ line_height / 2) * slice->texture_step;
}

void	draw_wall_column(t_engine *engine, t_beam *beam, int column)
{
	t_image	*texture;
	t_slice	slice;
	int		y;
	int		texture_y;
	int		color;

	texture = &engine->wall[beam->face];
	slice_prepare(beam, &slice, texture);
	y = slice.top;
	while (y <= slice.bottom)
	{
		texture_y = (int)slice.texture_pos;
		if (texture_y < 0)
			texture_y = 0;
		if (texture_y >= texture->height)
			texture_y = texture->height - 1;
		color = image_get_pixel(texture, slice.texture_x, texture_y);
		color = wall_tone(color, beam->distance);
		image_put_pixel(&engine->frame, column, y, color);
		slice.texture_pos += slice.texture_step;
		y++;
	}
}
