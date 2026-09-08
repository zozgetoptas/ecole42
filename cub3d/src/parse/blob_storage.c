/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   blob_storage.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/26 15:49:37 by ztoptas           #+#    #+#             */
/*   Updated: 2026/09/02 12:24:21 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include "cub3d.h"

void	blob_reset(t_blob *blob)
{
	blob->data = NULL;
	blob->length = 0;
	blob->capacity = 0;
}

void	blob_release(t_blob *blob)
{
	free(blob->data);
	blob_reset(blob);
}

static int	blob_grow(t_blob *blob, size_t required)
{
	char	*expanded;
	size_t	capacity;

	capacity = blob->capacity;
	if (capacity == 0)
		capacity = 4096;
	while (capacity < required && capacity <= (size_t)-1 / 2)
		capacity *= 2;
	if (capacity < required)
		return (0);
	expanded = malloc(capacity);
	if (!expanded)
		return (0);
	ft_memcpy(expanded, blob->data, blob->length);
	free(blob->data);
	blob->data = expanded;
	blob->capacity = capacity;
	return (1);
}

static int	chunk_is_text(const char *data, size_t length)
{
	size_t	index;

	index = 0;
	while (index < length)
	{
		if (data[index] == '\0')
			return (0);
		index++;
	}
	return (1);
}

int	blob_append(t_blob *blob, const char *data, size_t length)
{
	size_t	required;

	if (!chunk_is_text(data, length))
		return (0);
	if (blob->length == (size_t)-1)
		return (0);
	if (length > (size_t)-1 - blob->length - 1)
		return (0);
	required = blob->length + length + 1;
	if (required > blob->capacity)
	{
		if (!blob_grow(blob, required))
			return (0);
	}
	ft_memcpy(blob->data + blob->length, data, length);
	blob->length += length;
	blob->data[blob->length] = '\0';
	return (1);
}
