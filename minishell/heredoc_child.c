/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_child.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/09 12:33:51 by cozcelik          #+#    #+#             */
/*   Updated: 2026/05/16 07:12:32 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <readline/readline.h>
#include <signal.h>
#include <unistd.h>
#include <stdlib.h>

static void	heredoc_signal_handler(int sig)
{
	(void)sig;
	g_signal = SIGINT;
	close(STDIN_FILENO);
}

static void	process_heredoc_line(char *line, t_heredoc_args *args,
		int *should_exit)
{
	char	*expanded;

	if (!line)
	{
		write(2, "warning: here-document delimited by EOF\n", 41);
		*should_exit = 1;
		return ;
	}
	if (ft_strcmp(line, args->delimiter) == 0)
	{
		free(line);
		*should_exit = 1;
		return ;
	}
	if (args->has_quotes == 0)
	{
		expanded = expand_heredoc(line, args->env_list, args->garbage, 1);
		write(args->write_fd, expanded, ft_strlen(expanded));
	}
	else
		write(args->write_fd, line, ft_strlen(line));
	write(args->write_fd, "\n", 1);
	free(line);
}

void	heredoc_read_loop(t_heredoc_args *args)
{
	char	*line;
	int		should_exit;

	signal(SIGINT, heredoc_signal_handler);
	signal(SIGQUIT, SIG_IGN);
	should_exit = 0;
	while (!should_exit)
	{
		line = readline("> ");
		if (!line && g_signal == SIGINT)
		{
			close(args->write_fd);
			clear_garbage_collector(args->garbage);
			free_env_list(args->env_list);
			exit(130);
		}
		process_heredoc_line(line, args, &should_exit);
	}
	close(args->write_fd);
	clear_garbage_collector(args->garbage);
	free_env_list(args->env_list);
	exit(0);
}
