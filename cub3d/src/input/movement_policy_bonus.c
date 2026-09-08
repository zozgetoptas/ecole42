/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   movement_policy_bonus.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/26 15:48:26 by ztoptas           #+#    #+#             */
/*   Updated: 2026/09/02 12:23:34 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

#define PLAYER_RADIUS 0.20

static int	point_is_floor(const t_scene *scene, double x, double y)
{
	if (x < 0.0 || y < 0.0)
		return (0);
	return (map_at(scene, (int)x, (int)y) == '0');
}

int	movement_allowed(const t_scene *scene, double x, double y)
{
	return (point_is_floor(scene, x - PLAYER_RADIUS, y - PLAYER_RADIUS)
		&& point_is_floor(scene, x + PLAYER_RADIUS, y - PLAYER_RADIUS)
		&& point_is_floor(scene, x - PLAYER_RADIUS, y + PLAYER_RADIUS)
		&& point_is_floor(scene, x + PLAYER_RADIUS, y + PLAYER_RADIUS));
}
