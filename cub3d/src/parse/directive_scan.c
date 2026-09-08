/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   directive_scan.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/26 15:49:20 by ztoptas           #+#    #+#             */
/*   Updated: 2026/09/02 12:24:56 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	manifest_complete(const t_scene *scene)
{
	return (scene->texture_path[0] && scene->texture_path[1]
		&& scene->texture_path[2] && scene->texture_path[3]
		&& scene->color_ready[0] && scene->color_ready[1]);
}

static int	directive_kind(char *text)
{
	if (!ft_strncmp(text, "NO", 2) && ft_is_space(text[2]))
		return (TEX_NORTH);
	if (!ft_strncmp(text, "SO", 2) && ft_is_space(text[2]))
		return (TEX_SOUTH);
	if (!ft_strncmp(text, "WE", 2) && ft_is_space(text[2]))
		return (TEX_WEST);
	if (!ft_strncmp(text, "EA", 2) && ft_is_space(text[2]))
		return (TEX_EAST);
	if (text[0] == 'F' && ft_is_space(text[1]))
		return (4);
	if (text[0] == 'C' && ft_is_space(text[1]))
		return (5);
	return (-1);
}

static int	consume_directive(t_parser *parser, int kind, char *text)
{
	if (kind >= 0 && kind < 4)
		return (parse_texture(parser, kind, text + 2));
	if (kind == 4)
		return (parse_color(parser, FLOOR_COLOR, text + 1));
	return (parse_color(parser, CEILING_COLOR, text + 1));
}

static int	begin_map(t_parser *parser, int row, char *text)
{
	if (!manifest_complete(&parser->engine->scene))
	{
		if (map_line_candidate(text))
			parser->engine->error = "map starts before all scene elements";
		else
			parser->engine->error = "unknown scene element";
		return (0);
	}
	parser->map_start = row;
	return (1);
}

int	parse_directives(t_parser *parser)
{
	char	*text;
	int		row;
	int		kind;

	row = 0;
	while (row < parser->lines.count)
	{
		text = ft_skip_space(parser->lines.values[row]);
		if (*text == '\0')
			row++;
		else
		{
			kind = directive_kind(text);
			if (kind < 0)
				return (begin_map(parser, row, text));
			if (!consume_directive(parser, kind, text))
				return (0);
			row++;
		}
	}
	parser->engine->error = "map is missing";
	return (0);
}
