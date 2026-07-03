/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipe_handling.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/07 14:21:55 by ztoptas           #+#    #+#             */
/*   Updated: 2026/02/07 14:21:55 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <fcntl.h>

void	setup_child_redirections(t_command *cmd, int *pipes[], int info[2],
	t_grabe_col **garbage)
{
	setup_input_redirection(cmd, pipes, info[0], garbage);
	setup_output_redirection(cmd, pipes, info[0], info[1]);
}

static int	**create_pipes(int pipe_count, t_grabe_col **garbage)
{
	int	**pipes;
	int	i;

	pipes = ft_malloc(sizeof(int *) * pipe_count, garbage);
	if (!pipes)
		return (NULL);
	i = 0;
	while (i < pipe_count)
	{
		pipes[i] = ft_malloc(sizeof(int) * 2, garbage);
		if (!pipes[i])
			return (NULL);
		if (pipe(pipes[i]) == -1)
		{
			write(2, "minishell: pipe failed\n", 23);
			return (NULL);
		}
		i++;
	}
	return (pipes);
}

static pid_t	fork_and_execute_cmd(t_command *cmd, int idx,
	t_fork_context *ctx)
{
	pid_t	pid;
	int		info[2];

	pid = fork();
	if (pid == -1)
	{
		write(2, "minishell: fork failed\n", 23);
		exit(1);
	}
	if (pid == 0)
	{
		info[0] = idx;
		info[1] = ctx->pipe_count;
		setup_child_redirections(cmd, ctx->pipes, info, ctx->garbage);
		execute_child_process(cmd, &ctx->env_list, ctx->envp, ctx->garbage);
	}
	return (pid);
}

static pid_t	fork_and_execute_commands(t_command *cmd,
		t_fork_context *ctx)
{
	t_command	*current;
	pid_t		last_pid;
	int			idx;

	idx = 0;
	current = cmd;
	last_pid = -1;
	while (current)
	{
		last_pid = fork_and_execute_cmd(current, idx, ctx);
		if (last_pid == -1)
			return (-1);
		current = current->next_command;
		idx++;
	}
	return (last_pid);
}

int	execute_pipe_commands(t_command *command, t_env **env_list,
		char **envp, t_grabe_col **garbage)
{
	int				pipe_count;
	int				**pipes;
	pid_t			last_pid;
	t_fork_context	ctx;

	pipe_count = count_pipes(command);
	pipes = create_pipes(pipe_count, garbage);
	if (!pipes && pipe_count > 0)
		return (1);
	ctx.pipes = pipes;
	ctx.pipe_count = pipe_count;
	ctx.env_list = *env_list;
	ctx.envp = envp;
	ctx.garbage = garbage;
	last_pid = fork_and_execute_commands(command, &ctx);
	close_all_pipes((int **)pipes, pipe_count);
	return (wait_for_children(pipe_count + 1, last_pid));
}
