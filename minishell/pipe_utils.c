/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipe_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/07 15:49:51 by ztoptas           #+#    #+#             */
/*   Updated: 2026/02/07 15:49:51 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <unistd.h>
#include <stdio.h>
#include <fcntl.h>
#include <stdlib.h>

void	close_all_pipes(int *pipes[], int pipe_count)
{
	int	i;

	i = 0;
	while (i < pipe_count)
	{
		close(pipes[i][0]);
		close(pipes[i][1]);
		i++;
	}
}

static void	dup2_or_exit(int fd, int target, const char *error_msg)
{
	if (dup2(fd, target) == -1)
	{
		perror(error_msg);
		exit(1);
	}
}

static void	handle_heredoc_input(t_command *cmd, t_grabe_col **garbage)
{
	int	*heredoc_fd;

	if (cmd->heredoc_line == NULL)
		return ;
	heredoc_fd = (int *)ft_malloc(sizeof(int) * 2, garbage);
	if (pipe(heredoc_fd) == -1)
	{
		perror("pipe");
		exit(1);
	}
	write(heredoc_fd[1], cmd->heredoc_line, ft_strlen(cmd->heredoc_line));
	close(heredoc_fd[1]);
	dup2_or_exit(heredoc_fd[0], STDIN_FILENO, "dup2 heredoc pipe failed");
	close(heredoc_fd[0]);
}

void	setup_input_redirection(t_command *cmd, int *pipes[],
	int cmd_index, t_grabe_col **garbage)
{
	int	fd;

	if (cmd->is_heredoc)
		handle_heredoc_input(cmd, garbage);
	else if (cmd->input_filename != NULL)
	{
		fd = open(cmd->input_filename, O_RDONLY);
		if (fd == -1)
		{
			perror(cmd->input_filename);
			exit(1);
		}
		dup2_or_exit(fd, STDIN_FILENO, "dup2 input_fd failed");
		close(fd);
	}
	else if (cmd_index > 0)
	{
		dup2_or_exit(pipes[cmd_index - 1][0], STDIN_FILENO,
			"dup2 pipe input failed");
	}
}

void	setup_output_redirection(t_command *cmd, int *pipes[],
		int cmd_index, int pipe_count)
{
	int	fd;
	int	flags;

	if (cmd->output_filename != NULL)
	{
		flags = O_WRONLY | O_CREAT;
		if (cmd->output_append_mode)
			flags |= O_APPEND;
		else
			flags |= O_TRUNC;
		fd = open(cmd->output_filename, flags, 0644);
		if (fd == -1)
		{
			perror(cmd->output_filename);
			exit(1);
		}
		dup2_or_exit(fd, STDOUT_FILENO, "dup2 output_fd failed");
		close(fd);
	}
	else if (cmd->next_command != NULL)
		dup2_or_exit(pipes[cmd_index][1], STDOUT_FILENO,
			"dup2 pipe output failed");
	close_all_pipes(pipes, pipe_count);
}
