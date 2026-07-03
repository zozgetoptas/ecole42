/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_setup.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/09 11:21:13 by ztoptas           #+#    #+#             */
/*   Updated: 2026/05/17 10:46:24 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <stdlib.h>

static int	set_node_value(t_env *node, char *value)
{
	if (value != NULL)
	{
		node->key_value = env_strdup(value);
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

t_env	*create_env_node(char *key, char *value)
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
	if (!set_node_value(node, value))
		return (NULL);
	node->exit_status = 0;
	node->next_env = NULL;
	return (node);
}

void	env_add_back(t_env **head, t_env *new_node)
{
	t_env	*temp;

	if (!head || !new_node)
		return ;
	if (*head == NULL)
	{
		*head = new_node;
		return ;
	}
	temp = *head;
	while (temp->next_env != NULL)
		temp = temp->next_env;
	temp->next_env = new_node;
}
