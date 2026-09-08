/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   camera.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/26 15:48:57 by ztoptas           #+#    #+#             */
/*   Updated: 2026/09/02 12:24:27 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	camera_place(t_camera *camera, int x, int y, char direction)
{
	camera->pos_x = x + 0.5;
	camera->pos_y = y + 0.5;
	if (direction == 'N' || direction == 'S')
	{
		camera->dir_y = -1.0;
		camera->plane_x = 0.66;
		if (direction == 'S')
		{
			camera->dir_y = 1.0;
			camera->plane_x = -0.66;
		}
	}
	else
	{
		camera->dir_x = -1.0;
		camera->plane_y = -0.66;
		if (direction == 'E')
		{
			camera->dir_x = 1.0;
			camera->plane_y = 0.66;
		}
	}
}
