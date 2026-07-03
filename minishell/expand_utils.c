/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/09 11:22:14 by ztoptas           #+#    #+#             */
/*   Updated: 2026/05/16 07:22:18 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	toggle_quotes(char c, int *in_squote, int *in_dquote)
{
	if (*in_squote == 0 && *in_dquote == 0 && c == '\'')
		*in_squote = 1;
	else if (*in_squote == 1 && c == '\'')
		*in_squote = 0;
	else if (*in_squote == 0 && *in_dquote == 0 && c == '\"')
		*in_dquote = 1;
	else if (*in_dquote == 1 && c == '\"')
		*in_dquote = 0;
}

char	**init_expand_vars(char *str, int *idx, int len,
		t_grabe_col **garbage)
{
	char	**strs;

	idx[0] = 0;
	idx[1] = 0;
	strs = ft_malloc(sizeof(char *) * 2, garbage);
	strs[0] = str;
	strs[1] = ft_malloc(len + 1, garbage);
	return (strs);
}

int	ft_isalnum(char c)
{
	if ((c >= 'a' && c <= 'z')
		|| (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9'))
		return (1);
	return (0);
}

int	copy_env_val(char *dest, char *var_name, size_t var_len, t_env *env_list)
{
	t_env	*current;
	int		i;

	current = env_list;
	while (current)
	{
		if (ft_strlen(current->key) == var_len
			&& ft_strncmp(current->key, var_name, var_len) == 0)
		{
			if (!current->key_value)
				return (0);
			i = 0;
			while (current->key_value[i])
			{
				dest[i] = current->key_value[i];
				i++;
			}
			return (i);
		}
		current = current->next_env;
	}
	return (0);
}
