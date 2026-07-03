/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_helper.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/09 11:22:23 by ztoptas           #+#    #+#             */
/*   Updated: 2026/05/17 10:46:24 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <unistd.h>
#include <string.h>
#include <stdlib.h>

char	*extract_key(char *temp, char **val_ptr)
{
	char	*arg;
	char	*eq;

	eq = ft_strchr(temp, '=');
	if (eq)
	{
		arg = (char *)malloc(sizeof(char) * (eq - temp + 1));
		if (!arg)
			return (NULL);
		strncpy(arg, temp, eq - temp);
		arg[eq - temp] = '\0';
		*val_ptr = env_strdup(eq + 1);
		if (!*val_ptr)
		{
			free(arg);
			return (NULL);
		}
	}
	else
	{
		arg = env_strdup(temp);
		if (!arg)
			return (NULL);
	}
	return (arg);
}

static int	assign_val_to_node(t_env *node, char *val)
{
	if (val)
	{
		node->key_value = env_strdup(val);
		if (!node->key_value)
		{
			free(node->key);
			free(node);
			return (0);
		}
	}
	else
		node->key_value = NULL;
	return (1);
}

t_env	*create_exported_node(char *key, char *val)
{
	t_env	*node;

	node = (t_env *)malloc(sizeof(t_env));
	if (!node)
		return (NULL);
	node->key = env_strdup(key);
	if (!node->key)
	{
		free(node);
		return (NULL);
	}
	if (!assign_val_to_node(node, val))
		return (NULL);
	node->next_env = NULL;
	return (node);
}

void	append_to_list(t_env *list, t_env *node)
{
	while (list->next_env)
		list = list->next_env;
	list->next_env = node;
}
