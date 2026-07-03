/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wait_handling.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/31 14:35:43 by ztoptas           #+#    #+#             */
/*   Updated: 2026/05/16 03:49:37 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>
#include <stdlib.h>

static int	get_exit_code(int status)
{
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	else if (WIFSIGNALED(status))
		return (128 + WTERMSIG(status));
	return (0);
}

static void	handle_wait_signals(int sig_flag)
{
	if (sig_flag & 1)
		write(1, "\n", 1);
	else if (sig_flag & 2)
		write(1, "Quit (core dumped)\n", 19);
	setup_signal_prompt();
}

int	wait_for_children(int child_count, pid_t last_pid)
{
	int		status;
	int		exit_code;
	pid_t	pid;
	int		sig_flag;
	int		i;

	sig_flag = 0;
	exit_code = 0;
	i = -1;
	signal(SIGINT, SIG_IGN);
	signal(SIGQUIT, SIG_IGN);
	while (++i < child_count)
	{
		pid = waitpid(-1, &status, 0);
		if (WIFSIGNALED(status) && WTERMSIG(status) == SIGINT)
			sig_flag |= 1;
		else if (WIFSIGNALED(status) && WTERMSIG(status) == SIGQUIT)
			sig_flag |= 2;
		if (pid == last_pid)
			exit_code = get_exit_code(status);
	}
	handle_wait_signals(sig_flag);
	return (exit_code);
}

int	count_pipes(t_command *command)
{
	int			count;
	t_command	*current;

	count = 0;
	current = command;
	while (current)
	{
		if (current->next_command)
			count++;
		current = current->next_command;
	}
	return (count);
}

void	execute_child_process(t_command *cmd, t_env **env_list, char **envp,
	t_grabe_col **garbage)
{
	setup_child_signals();
	if (cmd->redirection_error)
	{
		clear_garbage_collector(garbage);
		free_env_list(*env_list);
		exit(1);
	}
	if (is_builtin(cmd->command_name))
		execute_builtin_child(cmd, env_list, garbage);
	else
		execute_external_child(cmd, env_list, envp, garbage);
}
