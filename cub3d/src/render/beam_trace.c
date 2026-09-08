/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   beam_trace.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/26 15:50:40 by ztoptas           #+#    #+#             */
/*   Updated: 2026/09/02 12:26:55 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include <math.h>

void	beam_walk(t_engine *engine, t_beam *beam)
{
	char	cell;

	cell = '0';
	while (cell != '1' && cell != ' ')
	{
		if (beam->side_x < beam->side_y)
		{
			beam->side_x += beam->delta_x;
			beam->cell_x += beam->step_x;
			beam->side = 0;
		}
		else
		{
			beam->side_y += beam->delta_y;
			beam->cell_y += beam->step_y;
			beam->side = 1;
		}
		cell = map_at(&engine->scene, beam->cell_x, beam->cell_y);
	}
}

static void	select_face(t_beam *beam)
{
	if (beam->side == 0 && beam->step_x > 0)
		beam->face = TEX_EAST;
	else if (beam->side == 0)
		beam->face = TEX_WEST;
	else if (beam->step_y > 0)
		beam->face = TEX_SOUTH;
	else
		beam->face = TEX_NORTH;
}

void	beam_finish(t_engine *engine, t_beam *beam)
{
	if (beam->side == 0)
		beam->distance = beam->side_x - beam->delta_x;
	else
		beam->distance = beam->side_y - beam->delta_y;
	if (beam->distance < 0.0001)
		beam->distance = 0.0001;
	if (beam->side == 0)
		beam->wall_x = engine->camera.pos_y
			+ beam->distance * beam->dir_y;
	else
		beam->wall_x = engine->camera.pos_x
			+ beam->distance * beam->dir_x;
	beam->wall_x -= floor(beam->wall_x);
	select_face(beam);
}
