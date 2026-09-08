/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   string_alloc.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/26 15:51:42 by ztoptas           #+#    #+#             */
/*   Updated: 2026/09/02 12:28:41 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include <stdlib.h>

char	*ft_strdup(const char *text)
{
	char	*copy;
	size_t	length;

	length = ft_strlen(text);
	copy = malloc(length + 1);
	if (!copy)
		return (NULL);
	ft_memcpy(copy, text, length);
	copy[length] = '\0';
	return (copy);
}

char	*ft_strndup(const char *text, size_t length)
{
	char	*copy;

	copy = malloc(length + 1);
	if (!copy)
		return (NULL);
	ft_memcpy(copy, text, length);
	copy[length] = '\0';
	return (copy);
}

void	free_string_array(char **values, int count)
{
	int	index;

	if (!values)
		return ;
	index = 0;
	while (index < count)
	{
		free(values[index]);
		index++;
	}
	free(values);
}
