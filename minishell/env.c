/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/09 11:21:46 by ztoptas           #+#    #+#             */
/*   Updated: 2026/05/09 11:21:46 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <unistd.h>
#include <stdlib.h>

int	my_env(t_env *env_list, t_command *command)
{
	t_env	*current;

	if (command->command_args[1] != NULL)
	{
		write(2, "minishell: env: too many arguments\n", 35);
		return (1);
	}
	current = env_list;
	while (current)
	{
		if (current->key_value)
		{
			write(1, current->key, ft_strlen(current->key));
			write(1, "=", 1);
			write(1, current->key_value, ft_strlen(current->key_value));
			write(1, "\n", 1);
		}
		current = current->next_env;
	}
	return (0);
}

void	free_env_list(t_env *env_list)
{
	t_env	*temp;

	while (env_list != NULL)
	{
		temp = env_list->next_env;
		if (env_list->key)
			free(env_list->key);
		if (env_list->key_value)
			free(env_list->key_value);
		free(env_list);
		env_list = temp;
	}
}
