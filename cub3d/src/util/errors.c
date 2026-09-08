/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   errors.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/26 15:51:32 by ztoptas           #+#    #+#             */
/*   Updated: 2026/09/02 12:28:27 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include <unistd.h>

int	print_error(const char *message)
{
	write(2, "Error\n", 6);
	if (message)
		write(2, message, ft_strlen(message));
	write(2, "\n", 1);
	return (1);
}

int	has_cub_extension(const char *path)
{
	size_t	length;

	length = ft_strlen(path);
	if (length < 4)
		return (0);
	return (ft_strncmp(path + length - 4, ".cub", 5) == 0);
}
