/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   beam_setup.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/26 15:50:34 by ztoptas           #+#    #+#             */
/*   Updated: 2026/09/02 12:26:42 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include <math.h>

void	beam_prepare(t_engine *engine, t_beam *beam, int column)
{
	double	camera_axis;

	camera_axis = 2.0 * column / (double)VIEW_WIDTH - 1.0;
	beam->dir_x = engine->camera.dir_x
		+ engine->camera.plane_x * camera_axis;
	beam->dir_y = engine->camera.dir_y
		+ engine->camera.plane_y * camera_axis;
	beam->cell_x = (int)engine->camera.pos_x;
	beam->cell_y = (int)engine->camera.pos_y;
	beam->delta_x = 1e30;
	beam->delta_y = 1e30;
	if (beam->dir_x != 0.0)
		beam->delta_x = fabs(1.0 / beam->dir_x);
	if (beam->dir_y != 0.0)
		beam->delta_y = fabs(1.0 / beam->dir_y);
}

void	beam_set_steps(t_engine *engine, t_beam *beam)
{
	if (beam->dir_x < 0.0)
	{
		beam->step_x = -1;
		beam->side_x = (engine->camera.pos_x - beam->cell_x)
			* beam->delta_x;
	}
	else
	{
		beam->step_x = 1;
		beam->side_x = (beam->cell_x + 1.0 - engine->camera.pos_x)
			* beam->delta_x;
	}
	if (beam->dir_y < 0.0)
	{
		beam->step_y = -1;
		beam->side_y = (engine->camera.pos_y - beam->cell_y)
			* beam->delta_y;
	}
	else
	{
		beam->step_y = 1;
		beam->side_y = (beam->cell_y + 1.0 - engine->camera.pos_y)
			* beam->delta_y;
	}
}
