/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pixel.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/26 15:51:13 by ztoptas           #+#    #+#             */
/*   Updated: 2026/09/02 12:27:59 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	image_put_pixel(t_image *image, int x, int y, int color)
{
	char	*address;

	if (x < 0 || y < 0 || x >= image->width || y >= image->height)
		return ;
	address = image->pixels + (y * image->line_size);
	address += x * (image->bits_per_pixel / 8);
	*(unsigned int *)address = (unsigned int)color;
}

int	image_get_pixel(const t_image *image, int x, int y)
{
	char	*address;

	if (x < 0 || y < 0 || x >= image->width || y >= image->height)
		return (0);
	address = image->pixels + (y * image->line_size);
	address += x * (image->bits_per_pixel / 8);
	return ((int)*(unsigned int *)address);
}
