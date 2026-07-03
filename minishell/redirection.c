/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirection.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/31 14:24:58 by ztoptas           #+#    #+#             */
/*   Updated: 2026/01/31 14:24:58 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>

static int	handle_input_file(t_command *command)
{
	int	fd;

	fd = open(command->input_filename, O_RDONLY);
	if (fd == -1)
	{
		perror(command->input_filename);
		return (-1);
	}
	if (dup2(fd, STDIN_FILENO) == -1)
	{
		perror("dup2 input_fd failed");
		close(fd);
		return (-1);
	}
	close(fd);
	return (0);
}

static int	handle_output_file(t_command *command)
{
	int	fd;
	int	flags;

	flags = O_WRONLY | O_CREAT;
	if (command->output_append_mode)
		flags |= O_APPEND;
	else
		flags |= O_TRUNC;
	fd = open(command->output_filename, flags, 0644);
	if (fd == -1)
	{
		perror(command->output_filename);
		return (-1);
	}
	if (dup2(fd, STDOUT_FILENO) == -1)
	{
		perror("dup2 output_fd failed");
		close(fd);
		return (-1);
	}
	close(fd);
	return (0);
}

int	handle_redirections(t_command *command)
{
	if (command->is_heredoc)
	{
		if (handle_heredoc(command) == -1)
			return (-1);
	}
	if (command->input_filename != NULL)
	{
		if (handle_input_file(command) == -1)
			return (-1);
	}
	if (command->output_filename != NULL)
	{
		if (handle_output_file(command) == -1)
			return (-1);
	}
	return (0);
}
