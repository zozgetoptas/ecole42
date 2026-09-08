/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   movement.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/26 15:48:38 by ztoptas           #+#    #+#             */
/*   Updated: 2026/09/02 12:23:53 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include <math.h>

static void	movement_vector(t_engine *engine, t_vec2 *vector)
{
	vector->x = 0.0;
	vector->y = 0.0;
	if (engine->keys.forward)
	{
		vector->x += engine->camera.dir_x;
		vector->y += engine->camera.dir_y;
	}
	if (engine->keys.backward)
	{
		vector->x -= engine->camera.dir_x;
		vector->y -= engine->camera.dir_y;
	}
	if (engine->keys.right)
	{
		vector->x -= engine->camera.dir_y;
		vector->y += engine->camera.dir_x;
	}
	if (engine->keys.left)
	{
		vector->x += engine->camera.dir_y;
		vector->y -= engine->camera.dir_x;
	}
}

static void	normalize_vector(t_vec2 *vector)
{
	double	length;

	length = sqrt(vector->x * vector->x + vector->y * vector->y);
	if (length > 0.0)
	{
		vector->x /= length;
		vector->y /= length;
	}
}

static void	apply_movement(t_engine *engine, t_vec2 *vector, double distance)
{
	double	next;

	next = engine->camera.pos_x + vector->x * distance;
	if (movement_allowed(&engine->scene, next, engine->camera.pos_y))
		engine->camera.pos_x = next;
	next = engine->camera.pos_y + vector->y * distance;
	if (movement_allowed(&engine->scene, engine->camera.pos_x, next))
		engine->camera.pos_y = next;
}

void	move_camera(t_engine *engine, double elapsed)
{
	t_vec2	vector;
	double	distance;

	movement_vector(engine, &vector);
	normalize_vector(&vector);
	distance = MOVE_SPEED * elapsed;
	apply_movement(engine, &vector, distance);
}
