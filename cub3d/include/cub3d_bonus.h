/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d_bonus.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/26 15:47:32 by ztoptas           #+#    #+#             */
/*   Updated: 2026/08/26 15:47:35 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_BONUS_H
# define CUB3D_BONUS_H

# include "cub3d.h"

# define RADAR_LEFT 18
# define RADAR_TOP 18
# define RADAR_CELL 10
# define RADAR_RADIUS 4
# define RADAR_SPAN 9

typedef struct s_bonus_rect
{
	int	x;
	int	y;
	int	width;
	int	height;
}	t_bonus_rect;

#endif
