/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_detect.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/26 15:50:11 by ztoptas           #+#    #+#             */
/*   Updated: 2026/09/07 12:13:00 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

int	map_symbol(char value)
{
	return (value == ' ' || value == '0' || value == '1'
		|| value == 'N' || value == 'S' || value == 'E' || value == 'W');
}

int	map_line_candidate(const char *line)
{
	int	index;
	int	has_cell;

	index = 0;
	has_cell = 0;
	while (line[index])
	{
		if (!map_symbol(line[index]))
			return (0);
		if (line[index] != ' ')
			has_cell = 1;
		index++;
	}
	return (has_cell);
}
