/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   manifest.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/26 15:49:58 by ztoptas           #+#    #+#             */
/*   Updated: 2026/09/02 12:25:40 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	parse_manifest(t_engine *engine, const char *path)
{
	t_parser	parser;
	int			valid;

	ft_bzero(&parser, sizeof(t_parser));
	parser.engine = engine;
	parser.map_start = -1;
	if (!document_load(&parser, path))
		return (0);
	valid = parse_directives(&parser);
	if (valid)
		valid = map_build(&parser);
	if (valid)
		valid = map_validate(&parser);
	document_free(&parser.lines);
	return (valid);
}
