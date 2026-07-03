/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_handling.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/31 14:25:46 by ztoptas           #+#    #+#             */
/*   Updated: 2026/01/31 14:25:46 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <stdlib.h>

int	count_env_vars(t_env *env_list)
{
	int		count;
	t_env	*current;

	count = 0;
	current = env_list;
	while (current)
	{
		count++;
		current = current->next_env;
	}
	return (count);
}

void	set_env_value(t_env **env_list, const char *key, const char *value)
{
	t_env	*curr;
	char	*new_val;

	curr = *env_list;
	while (curr)
	{
		if (ft_strlen(curr->key) == ft_strlen(key)
			&& ft_strcmp(curr->key, key) == 0)
		{
			new_val = NULL;
			if (value)
			{
				new_val = env_strdup(value);
				if (!new_val)
					return ;
			}
			if (curr->key_value)
				free(curr->key_value);
			curr->key_value = new_val;
			return ;
		}
		curr = curr->next_env;
	}
	env_add_back(env_list, create_env_node((char *)key, (char *)value));
}

char	*create_env_str(t_env *node, t_grabe_col **garbage)
{
	char	*str1;
	char	*str2;

	if (!node || !node->key || !node->key_value)
		return (NULL);
	str1 = ft_strjoin(node->key, "=", garbage);
	str2 = ft_strjoin(str1, node->key_value, garbage);
	return (str2);
}

static int	get_env_count(t_env *env_list)
{
	int	count;

	count = 0;
	while (env_list)
	{
		if (env_list->key && env_list->key_value)
			count++;
		env_list = env_list->next_env;
	}
	return (count);
}

char	**create_env_arr(t_env *env_list, t_grabe_col **garbage)
{
	char	**env_arr;
	char	*env_str;
	int		count;
	int		i;

	count = get_env_count(env_list);
	env_arr = (char **)ft_malloc(sizeof(char *) * (count + 1), garbage);
	if (!env_arr)
		return (NULL);
	i = 0;
	while (env_list)
	{
		if (env_list->key && env_list->key_value)
		{
			env_str = create_env_str(env_list, garbage);
			if (env_str)
				env_arr[i++] = env_str;
		}
		env_list = env_list->next_env;
	}
	env_arr[i] = NULL;
	return (env_arr);
}
