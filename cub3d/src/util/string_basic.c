/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   string_basic.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/26 15:51:46 by ztoptas           #+#    #+#             */
/*   Updated: 2026/09/02 12:28:52 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

size_t	ft_strlen(const char *text)
{
	size_t	length;

	length = 0;
	while (text && text[length])
		length++;
	return (length);
}

int	ft_strncmp(const char *left, const char *right, size_t length)
{
	size_t	index;

	index = 0;
	while (index < length && left[index] && left[index] == right[index])
		index++;
	if (index == length)
		return (0);
	return ((unsigned char)left[index] - (unsigned char)right[index]);
}

int	ft_is_space(char value)
{
	return (value == ' ' || value == '\t' || value == '\r'
		|| value == '\n' || value == '\v' || value == '\f');
}

char	*ft_skip_space(char *text)
{
	while (*text && ft_is_space(*text))
		text++;
	return (text);
}
