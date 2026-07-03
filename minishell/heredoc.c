/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/09 14:28:16 by cozcelik          #+#    #+#             */
/*   Updated: 2026/05/17 08:19:40 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>
#include <stdlib.h>

static void	heredoc_read_buffer(int fd, t_grabe_col **garbage,
		char **content)
{
	char		*buffer;
	ssize_t		bytes;

	buffer = (char *)ft_malloc(sizeof(char) * HEREDOC_BUF_SIZE + 1, garbage);
	while (1)
	{
		bytes = read(fd, buffer, HEREDOC_BUF_SIZE);
		if (bytes <= 0)
			break ;
		buffer[bytes] = '\0';
		*content = ft_strjoin(*content, buffer, garbage);
	}
	close(fd);
}

static int	read_heredoc_content(int fd, t_grabe_col **garbage,
		t_command *command)
{
	char	*content;

	content = ft_strdup("", garbage);
	heredoc_read_buffer(fd, garbage, &content);
	command->heredoc_line = content;
	command->is_heredoc = 1;
	return (0);
}

static int	handle_parent_wait(pid_t pid, int *pipefd)
{
	int	status;

	close(pipefd[1]);
	waitpid(pid, &status, 0);
	setup_signal_prompt();
	if (WIFEXITED(status) && WEXITSTATUS(status) == 130)
	{
		close(pipefd[0]);
		g_signal = SIGINT;
		write(1, "\n", 1);
		return (-1);
	}
	if (WIFSIGNALED(status) && WTERMSIG(status) == SIGINT)
	{
		close(pipefd[0]);
		g_signal = SIGINT;
		write(1, "\n", 1);
		return (-1);
	}
	return (0);
}

static int	setup_fork_and_wait(t_heredoc_args *args, int *pipefd)
{
	pid_t	pid;

	args->write_fd = pipefd[1];
	pid = fork();
	if (pid == -1)
	{
		close(pipefd[0]);
		close(pipefd[1]);
		return (-1);
	}
	if (pid == 0)
	{
		close(pipefd[0]);
		heredoc_read_loop(args);
	}
	return (handle_parent_wait(pid, pipefd));
}

int	heredoc_with_fork(char *delimiter, t_command *command,
		t_grabe_col **garbage, t_env *env_list)
{
	t_heredoc_args	args;
	int				*pipefd;

	pipefd = (int *)ft_malloc(sizeof(int) * 2, garbage);
	args.delimiter = delimiter;
	args.env_list = env_list;
	args.garbage = garbage;
	args.has_quotes = command->has_quotes;
	g_signal = 0;
	if (pipe(pipefd) == -1)
		return (-1);
	signal(SIGINT, SIG_IGN);
	if (setup_fork_and_wait(&args, pipefd) == -1)
		return (-1);
	return (read_heredoc_content(pipefd[0], garbage, command));
}
