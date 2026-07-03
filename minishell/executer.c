/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executer.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/09 11:21:55 by ztoptas           #+#    #+#             */
/*   Updated: 2026/05/17 11:49:04 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <fcntl.h>

static int	handle_single_command(t_command *cmd, t_env **env_list,
		char **envp, t_grabe_col **garbage)
{
	int		i;
	char	**new_envp;
	int		res;
	char	**args;

	args = cmd->command_args;
	if (is_builtin(cmd->command_name))
		res = execute_builtin(cmd, env_list, garbage);
	else
	{
		new_envp = create_env_arr(*env_list, garbage);
		if (!new_envp)
			new_envp = envp;
		res = execute_external(cmd, env_list, new_envp, garbage);
	}
	if (args && args[0])
	{
		i = 0;
		while (args[i + 1])
			i++;
		set_env_value(env_list, "_", args[i]);
	}
	return (res);
}

static int	check_pipe_in_chain(t_command *command)
{
	t_command	*current;

	current = command;
	while (current)
	{
		if (current->is_pipe)
			return (1);
		current = current->next_command;
	}
	return (0);
}

int	executer(t_command *command, t_env **env_list, char **envp,
		t_grabe_col **garbage)
{
	int		exit_status;
	int		has_pipe;

	if (!command)
		return (1);
	has_pipe = check_pipe_in_chain(command);
	if (command->redirection_error && !has_pipe)
		return (1);
	if (has_pipe)
		return (execute_pipe_commands(command, env_list, envp, garbage));
	if (!command->command_name || command->command_name[0] == '\0')
		return (0);
	clean_empty_args(command, garbage);
	if (!command->command_name || command->command_name[0] == '\0')
		return (0);
	exit_status = handle_single_command(command, env_list, envp, garbage);
	if (exit_status == -1)
		return (1);
	return (exit_status);
}
