/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   external_executer.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/31 14:35:43 by ztoptas           #+#    #+#             */
/*   Updated: 2026/01/31 14:35:43 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <signal.h>

static void	setup_signals_child(void)
{
	signal(SIGINT, SIG_DFL);
	signal(SIGQUIT, SIG_DFL);
	signal(SIGTERM, SIG_DFL);
}

static int	handle_missing_path(t_command *command)
{
	const char	*cmd;

	cmd = command->command_args[0];
	if (is_direct_path(cmd))
		return (handle_direct_path_error(cmd));
	if (!command->command_args[0] || command->command_args[0][0] == '\0')
		return (127);
	write(2, command->command_args[0], ft_strlen(command->command_args[0]));
	write(2, ": command not found", 19);
	write(2, "\n", 1);
	return (127);
}

static void	cleanup_and_exit(t_fork_context *ctx, int exit_code)
{
	clear_garbage_collector(ctx->garbage);
	free_env_list(ctx->env_list);
	exit(exit_code);
}

static void	execute_child(char *command_path, t_command *command,
	t_fork_context *ctx)
{
	setup_signals_child();
	if (handle_redirections(command) == -1)
		cleanup_and_exit(ctx, 1);
	close_fds(command);
	if (check_path_is_directory(command_path))
		cleanup_and_exit(ctx, 126);
	if (check_path_executable(command_path))
		cleanup_and_exit(ctx, 126);
	execve(command_path, command->command_args, ctx->envp);
	write(2, "minishell: execve failed\n", 25);
	cleanup_and_exit(ctx, 127);
}

int	execute_external(t_command *command, t_env **env_list, char **envp,
		t_grabe_col **garbage)
{
	char			*command_path;
	pid_t			pid;
	t_fork_context	ctx;

	if (!command->command_args[0] || command->command_args[0][0] == '\0')
		return (handle_missing_path(command));
	command_path = find_command_path(command->command_args[0], envp, garbage);
	if (!command_path)
		return (handle_missing_path(command));
	ctx.pipes = NULL;
	ctx.pipe_count = 0;
	ctx.env_list = *env_list;
	ctx.envp = envp;
	ctx.garbage = garbage;
	pid = fork();
	if (pid == 0)
		execute_child(command_path, command, &ctx);
	else if (pid > 0)
	{
		g_signal = -ft_abs(g_signal);
		return (handle_parent_process(pid));
	}
	write(2, "minishell: fork failed\n", 23);
	return (1);
}
