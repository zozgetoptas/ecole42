/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotation.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/26 15:48:42 by ztoptas           #+#    #+#             */
/*   Updated: 2026/09/02 12:24:01 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include <math.h>

static void	rotate_pair(double *x, double *y, double cosine, double sine)
{
	double	old_x;

	old_x = *x;
	*x = old_x * cosine - *y * sine;
	*y = old_x * sine + *y * cosine;
}

void	rotate_camera(t_engine *engine, double elapsed)
{
	double	angle;
	double	cosine;
	double	sine;

	angle = (engine->keys.turn_right - engine->keys.turn_left);
	angle *= ROTATE_SPEED * elapsed;
	if (angle == 0.0)
		return ;
	cosine = cos(angle);
	sine = sin(angle);
	rotate_pair(&engine->camera.dir_x, &engine->camera.dir_y, cosine, sine);
	rotate_pair(&engine->camera.plane_x, &engine->camera.plane_y,
		cosine, sine);
}
