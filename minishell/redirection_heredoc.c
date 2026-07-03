/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirection_heredoc.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/09 13:35:51 by cozcelik          #+#    #+#             */
/*   Updated: 2026/05/16 00:58:53 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <unistd.h>
#include <stdio.h>

int	handle_heredoc(t_command *command)
{
	int	pipefd[2];

	if (pipe(pipefd) == -1)
	{
		perror("pipe failed");
		return (-1);
	}
	write(pipefd[1], command->heredoc_line, ft_strlen(command->heredoc_line));
	close(pipefd[1]);
	if (dup2(pipefd[0], STDIN_FILENO) == -1)
	{
		perror("dup2 heredoc failed");
		close(pipefd[0]);
		return (-1);
	}
	close(pipefd[0]);
	return (0);
}
