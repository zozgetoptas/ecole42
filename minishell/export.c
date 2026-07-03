/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/12 14:00:00 by ztoptas           #+#    #+#             */
/*   Updated: 2025/12/12 14:00:00 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <unistd.h>
#include <stdio.h>

int	is_valid_variable_name(const char *name)
{
	int	i;

	if (!name || !name[0])
		return (0);
	if (!(name[0] == '_' || (name[0] >= 'a' && name[0] <= 'z')
			|| (name[0] >= 'A' && name[0] <= 'Z')))
		return (0);
	i = 1;
	while (name[i])
	{
		if (!(name[i] == '_' || (name[i] >= 'a' && name[i] <= 'z')
				|| (name[i] >= 'A' && name[i] <= 'Z')
				|| (name[i] >= '0' && name[i] <= '9')))
			return (0);
		i++;
	}
	return (1);
}

static void	print_export_line(t_env *node)
{
	if (ft_strcmp(node->key, "_") == 0)
		return ;
	write(1, "declare -x ", 11);
	write(1, node->key, ft_strlen(node->key));
	if (node->key_value != NULL)
	{
		write(1, "=\"", 2);
		write(1, node->key_value, ft_strlen(node->key_value));
		write(1, "\"", 1);
	}
	write(1, "\n", 1);
}

static void	print_all_exported(t_env *env_list)
{
	t_env	*current;
	t_env	*min;
	t_env	*last_printed;

	last_printed = NULL;
	while (1)
	{
		min = NULL;
		current = env_list;
		while (current)
		{
			if ((!last_printed
					|| ft_strcmp(current->key, last_printed->key) > 0)
				&& (!min || ft_strcmp(current->key, min->key) < 0))
				min = current;
			current = current->next_env;
		}
		if (!min)
			break ;
		print_export_line(min);
		last_printed = min;
	}
}

int	my_export(t_command *command, t_env **env_list, t_grabe_col **garbage)
{
	int	i;

	if (command->command_args[1] == NULL)
	{
		print_all_exported(*env_list);
		return (0);
	}
	i = 1;
	while (command->command_args[i] != NULL)
	{
		if (split_and_export(command, i, env_list, garbage))
			return (1);
		i++;
	}
	return (0);
}
