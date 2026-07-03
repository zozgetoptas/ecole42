/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   libft_memory.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/09 12:37:05 by cozcelik          #+#    #+#             */
/*   Updated: 2026/05/17 10:04:29 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stddef.h>
#include <stdlib.h>
#include "minishell.h"

char	*ft_strdup(const char *s1, t_grabe_col **garbage)
{
	size_t	len;
	char	*dup;
	size_t	i;

	if (!s1)
		return (NULL);
	len = ft_strlen(s1);
	dup = (char *)ft_malloc(len + 1, garbage);
	if (!dup)
		return (NULL);
	i = 0;
	while (i < len)
	{
		dup[i] = s1[i];
		i++;
	}
	dup[i] = '\0';
	return (dup);
}

char	*env_strdup(const char *s)
{
	char	*copy;
	int		i;
	int		len;

	if (!s)
		return (NULL);
	len = 0;
	while (s[len])
		len++;
	copy = (char *)malloc(sizeof(char) * (len + 1));
	if (!copy)
		return (NULL);
	i = 0;
	while (s[i])
	{
		copy[i] = s[i];
		i++;
	}
	copy[i] = '\0';
	return (copy);
}

char	*ft_substr(char const *s, unsigned int start, size_t len,
	t_grabe_col **garbage)
{
	char	*sub;
	size_t	s_len;
	size_t	i;

	if (!s)
		return (NULL);
	s_len = ft_strlen(s);
	if (start >= s_len)
		return (ft_strdup("", garbage));
	if (len > s_len - start)
		len = s_len - start;
	sub = (char *)ft_malloc(sizeof(char) * (len + 1), garbage);
	if (!sub)
		return (NULL);
	i = 0;
	while (i < len)
	{
		sub[i] = s[start + i];
		i++;
	}
	sub[i] = '\0';
	return (sub);
}

char	*ft_strjoin(char const *s1, char const *s2, t_grabe_col **garbage)
{
	size_t	len1;
	size_t	len2;
	char	*joined;
	int		i;
	int		j;

	if (!s1 || !s2)
		return (NULL);
	len1 = ft_strlen(s1);
	len2 = ft_strlen(s2);
	joined = (char *)ft_malloc(len1 + len2 + 1, garbage);
	if (!joined)
		return (NULL);
	i = -1;
	while (++i < (int)len1)
		joined[i] = s1[i];
	j = -1;
	while (++j < (int)len2)
		joined[i + j] = s2[j];
	joined[i + j] = '\0';
	return (joined);
}
