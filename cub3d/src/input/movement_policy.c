/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   movement_policy.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/26 15:48:32 by ztoptas           #+#    #+#             */
/*   Updated: 2026/09/02 12:23:37 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	movement_allowed(const t_scene *scene, double x, double y)
{
	if (x < 0.0 || y < 0.0)
		return (0);
	return (map_at(scene, (int)x, (int)y) != ' ');
}
