/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unset.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/12 15:09:03 by ztoptas           #+#    #+#             */
/*   Updated: 2025/12/12 15:09:03 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <stdlib.h>

static void	remove_env_node(t_env **env_list, char *key)
{
	t_env	*current;
	t_env	*prev;

	if (!env_list || !*env_list || !key)
		return ;
	prev = NULL;
	current = *env_list;
	while (current)
	{
		if (ft_strcmp(current->key, key) == 0)
		{
			if (prev)
				prev->next_env = current->next_env;
			else
				*env_list = current->next_env;
			free(current->key);
			if (current->key_value)
				free(current->key_value);
			free(current);
			return ;
		}
		prev = current;
		current = current->next_env;
	}
}

int	my_unset(t_command *command, t_env **env_list)
{
	int	i;

	if (!command || !command->command_args || !env_list)
		return (0);
	i = 1;
	while (command->command_args[i] != NULL)
	{
		remove_env_node(env_list, command->command_args[i]);
		i++;
	}
	return (0);
}
