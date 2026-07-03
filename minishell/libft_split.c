/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   libft_split.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/09 12:37:13 by cozcelik          #+#    #+#             */
/*   Updated: 2026/05/17 10:08:36 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stddef.h>
#include <stdlib.h>
#include "minishell.h"

size_t	count_parts(const char *s, char c)
{
	size_t	count;
	int		in_part;

	count = 0;
	in_part = 0;
	while (*s)
	{
		if (*s != c && in_part == 0)
		{
			in_part = 1;
			count++;
		}
		else if (*s == c)
			in_part = 0;
		s++;
	}
	return (count);
}

static int	split_parts(char **split, const char *s, char c,
	t_grabe_col **garbage)
{
	size_t	i;
	size_t	j;
	int		start;

	i = 0;
	j = 0;
	start = -1;
	while (i <= ft_strlen(s))
	{
		if (s[i] != c && start < 0)
			start = i;
		else if ((s[i] == c || i == ft_strlen(s)) && start >= 0)
		{
			split[j] = ft_substr(s, start, i - start, garbage);
			if (!split[j])
				return (j);
			j++;
			start = -1;
		}
		i++;
	}
	split[j] = NULL;
	return (-1);
}

char	**ft_split(char const *s, char c, t_grabe_col **garbage)
{
	char	**splitted;
	int		ret_val;
	size_t	parts;

	if (!s)
		return (NULL);
	parts = count_parts(s, c) + 1;
	splitted = (char **)ft_malloc(parts * sizeof(char *), garbage);
	if (!splitted)
		return (NULL);
	ret_val = split_parts(splitted, s, c, garbage);
	if (ret_val >= 0)
		return (NULL);
	return (splitted);
}
