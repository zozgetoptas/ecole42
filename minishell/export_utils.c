/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/12 14:00:00 by ztoptas           #+#    #+#             */
/*   Updated: 2026/05/17 10:46:24 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <unistd.h>
#include <string.h>
#include <stdlib.h>

static int	is_valid_variable_name(const char *name)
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

static void	print_export_error(char *arg)
{
	write(2, "minishell: export: `", 20);
	write(2, arg, ft_strlen(arg));
	write(2, "': not a valid identifier\n", 26);
}

static void	handle_export(t_env **list, char *key, char *val)
{
	t_env	*curr;

	curr = *list;
	while (curr && ft_strcmp(curr->key, key) != 0)
		curr = curr->next_env;
	if (curr)
	{
		if (val)
		{
			free(curr->key_value);
			curr->key_value = env_strdup(val);
		}
		return ;
	}
	curr = create_exported_node(key, val);
	if (!curr)
		return ;
	if (!*list)
		*list = curr;
	else
		append_to_list(*list, curr);
}

static int	free_and_return(char *temp, char *arg, char *val, int ret_val)
{
	if (temp)
		free(temp);
	if (arg)
		free(arg);
	if (val)
		free(val);
	return (ret_val);
}

int	split_and_export(t_command *cmd, int idx, t_env **env_list,
	t_grabe_col **garbage)
{
	char	*temp;
	char	*arg;
	char	*val;

	(void)garbage;
	val = NULL;
	temp = env_strdup(cmd->command_args[idx]);
	if (!temp)
		return (1);
	arg = extract_key(temp, &val);
	if (!arg)
		return (free_and_return(temp, NULL, val, 1));
	if (!is_valid_variable_name(arg))
	{
		print_export_error(cmd->command_args[idx]);
		return (free_and_return(temp, arg, val, 1));
	}
	handle_export(env_list, arg, val);
	return (free_and_return(temp, arg, val, 0));
}
