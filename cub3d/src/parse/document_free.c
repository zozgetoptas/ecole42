/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   document_free.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/26 15:49:28 by ztoptas           #+#    #+#             */
/*   Updated: 2026/09/02 12:25:02 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	document_free(t_lines *lines)
{
	free_string_array(lines->values, lines->count);
	lines->values = NULL;
	lines->count = 0;
}
