/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   memory.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/26 15:51:37 by ztoptas           #+#    #+#             */
/*   Updated: 2026/09/02 12:28:34 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	ft_bzero(void *memory, size_t length)
{
	unsigned char	*bytes;

	bytes = memory;
	while (length > 0)
	{
		*bytes = 0;
		bytes++;
		length--;
	}
}

void	ft_memcpy(void *target, const void *source, size_t length)
{
	unsigned char		*destination;
	const unsigned char	*origin;

	destination = target;
	origin = source;
	while (length > 0)
	{
		*destination++ = *origin++;
		length--;
	}
}
