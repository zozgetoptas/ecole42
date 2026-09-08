/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   document_lines.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/26 15:49:45 by ztoptas           #+#    #+#             */
/*   Updated: 2026/09/02 12:25:21 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include <stdlib.h>

static int	count_blob_lines(const t_blob *blob)
{
	size_t	index;
	int		count;

	index = 0;
	count = 0;
	while (index < blob->length)
	{
		if (blob->data[index] == '\n')
			count++;
		index++;
	}
	if (blob->length > 0 && blob->data[blob->length - 1] != '\n')
		count++;
	return (count);
}

static char	*copy_document_line(const char *data, size_t length)
{
	if (length > 0 && data[length - 1] == '\r')
		length--;
	return (ft_strndup(data, length));
}

static size_t	find_line_end(const t_blob *blob, size_t start)
{
	size_t	end;

	end = start;
	while (end < blob->length && blob->data[end] != '\n')
		end++;
	return (end);
}

static int	allocate_line_vector(t_parser *parser, int count)
{
	parser->lines.count = count;
	parser->lines.values = malloc(sizeof(char *) * (count + 1));
	if (!parser->lines.values)
	{
		parser->engine->error = "line allocation failed";
		return (0);
	}
	ft_bzero(parser->lines.values, sizeof(char *) * (count + 1));
	return (1);
}

int	lines_from_blob(t_parser *parser, const t_blob *blob)
{
	size_t	start;
	size_t	end;
	int		row;

	if (!allocate_line_vector(parser, count_blob_lines(blob)))
		return (0);
	start = 0;
	row = 0;
	while (row < parser->lines.count)
	{
		end = find_line_end(blob, start);
		parser->lines.values[row] = copy_document_line(blob->data + start,
				end - start);
		if (!parser->lines.values[row])
		{
			parser->engine->error = "line allocation failed";
			document_free(&parser->lines);
			return (0);
		}
		start = end + (end < blob->length);
		row++;
	}
	return (1);
}
