/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wall_tone_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/26 15:51:28 by ztoptas           #+#    #+#             */
/*   Updated: 2026/09/07 12:12:46 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

int	wall_tone(int color, double distance)
{
	double	light;
	int		red;
	int		green;
	int		blue;

	light = 1.05 / (1.0 + distance * 0.11);
	if (light > 1.0)
		light = 1.0;
	if (light < 0.35)
		light = 0.35;
	red = ((color >> 16) & 255) * light;
	green = ((color >> 8) & 255) * light;
	blue = (color & 255) * light;
	return ((red << 16) | (green << 8) | blue);
}
