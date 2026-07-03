/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   external_executer_helper.c                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/31 14:35:43 by ztoptas           #+#    #+#             */
/*   Updated: 2026/05/09 18:46:16 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <unistd.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <stdlib.h>

int	check_path_is_directory(char *cmd_path)
{
	struct stat	st;

	if (stat(cmd_path, &st) == 0 && S_ISDIR(st.st_mode))
	{
		write(2, "minishell: ", 11);
		write(2, cmd_path, ft_strlen(cmd_path));
		write(2, ": Is a directory\n", 17);
		return (1);
	}
	return (0);
}

int	check_path_executable(char *cmd_path)
{
	struct stat	st;

	if (stat(cmd_path, &st) == 0 && !(st.st_mode & S_IXUSR))
	{
		write(2, "minishell: ", 11);
		write(2, cmd_path, ft_strlen(cmd_path));
		write(2, ": Permission denied\n", 20);
		return (1);
	}
	return (0);
}

int	is_direct_path(const char *cmd)
{
	if (cmd[0] == '/')
		return (1);
	if (cmd[0] == '.' && cmd[1] == '/')
		return (1);
	return (0);
}

int	handle_direct_path_error(const char *cmd)
{
	struct stat	st;

	if (stat(cmd, &st) == 0)
	{
		write(2, "minishell: ", 11);
		write(2, cmd, ft_strlen(cmd));
		write(2, ": Permission denied\n", 20);
		return (126);
	}
	write(2, "minishell: ", 11);
	write(2, cmd, ft_strlen(cmd));
	write(2, ": No such file or directory\n", 28);
	return (127);
}

int	handle_parent_process(pid_t pid)
{
	int	status;

	signal(SIGINT, SIG_IGN);
	signal(SIGQUIT, SIG_IGN);
	waitpid(pid, &status, 0);
	if (WIFSIGNALED(status))
	{
		if (WTERMSIG(status) == SIGINT)
		{
			if (isatty(STDOUT_FILENO))
				write(1, "\n", 1);
		}
		else if (WTERMSIG(status) == SIGQUIT)
		{
			if (isatty(STDOUT_FILENO))
				write(1, "Quit (core dumped)\n", 20);
		}
	}
	setup_signal_prompt();
	g_signal = ft_abs(g_signal);
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	else if (WIFSIGNALED(status))
		return (128 + WTERMSIG(status));
	return (1);
}
