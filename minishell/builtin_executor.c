/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_executor.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/09 11:19:38 by ztoptas           #+#    #+#             */
/*   Updated: 2026/05/09 11:19:38 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <unistd.h>

static int	setup_redirections(t_command *command, int *saved_stdout,
		int *saved_stdin)
{
	*saved_stdout = -1;
	*saved_stdin = -1;
	if ((command->output_filename != NULL) || (command->input_filename != NULL)
		|| command->is_heredoc)
	{
		*saved_stdout = dup(STDOUT_FILENO);
		*saved_stdin = dup(STDIN_FILENO);
		if (*saved_stdout == -1 || *saved_stdin == -1)
		{
			if (*saved_stdout != -1)
				close(*saved_stdout);
			if (*saved_stdin != -1)
				close(*saved_stdin);
			return (-1);
		}
		if (handle_redirections(command) == -1)
		{
			dup2(*saved_stdout, STDOUT_FILENO);
			dup2(*saved_stdin, STDIN_FILENO);
			close(*saved_stdout);
			close(*saved_stdin);
			return (-1);
		}
	}
	return (0);
}

static void	restore_redirections(int saved_stdout, int saved_stdin)
{
	if (saved_stdout != -1)
	{
		dup2(saved_stdout, STDOUT_FILENO);
		close(saved_stdout);
	}
	if (saved_stdin != -1)
	{
		dup2(saved_stdin, STDIN_FILENO);
		close(saved_stdin);
	}
}

static int	execute_command(char *cmd_name, t_command *command,
		t_env **env_list, t_grabe_col **garbage)
{
	if (ft_strcmp(cmd_name, "echo") == 0)
		return (my_echo(command));
	else if (ft_strcmp(cmd_name, "cd") == 0)
		return (my_cd(command, env_list));
	else if (ft_strcmp(cmd_name, "pwd") == 0)
		return (my_pwd(*env_list, garbage));
	else if (ft_strcmp(cmd_name, "export") == 0)
		return (my_export(command, env_list, garbage));
	else if (ft_strcmp(cmd_name, "unset") == 0)
		return (my_unset(command, env_list));
	else if (ft_strcmp(cmd_name, "env") == 0)
		return (my_env(*env_list, command));
	else if (ft_strcmp(cmd_name, "exit") == 0)
		return (my_exit(command, garbage, env_list));
	return (-1);
}

int	execute_builtin(t_command *cmd, t_env **env_list, t_grabe_col **garbage)
{
	int	saved_stdout;
	int	saved_stdin;
	int	result;
	int	i;

	if (setup_redirections(cmd, &saved_stdout, &saved_stdin) == -1)
		return (-1);
	result = execute_command(cmd->command_args[0], cmd, env_list, garbage);
	restore_redirections(saved_stdout, saved_stdin);
	i = 0;
	while (cmd->command_args[i])
		i++;
	if (i == 0)
		set_env_value(env_list, "_", "]");
	else if (i > 0)
		set_env_value(env_list, "_", cmd->command_args[i - 1]);
	return (result);
}
