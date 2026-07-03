/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_fd.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/11 10:28:19 by ztoptas           #+#    #+#             */
/*   Updated: 2026/05/16 06:33:52 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>

static int	check_fd_access(t_token *tok, t_grabe_col **garbage,
							t_env *env)
{
	char	*file_name;
	char	*expanded;
	int		fd;

	expanded = expand(tok->next_token->value, env, garbage);
	file_name = edit_str(expanded);
	if (tok->type == TOK_REDIR_IN)
		fd = open(file_name, O_RDONLY);
	else
		fd = open(file_name, O_WRONLY | O_CREAT, 0644);
	if (fd == -1)
	{
		perror(file_name);
		return (-1);
	}
	close(fd);
	return (0);
}

static int	validate_redirections(t_token *token, t_grabe_col **garbage,
		t_env *env_list)
{
	while (token && token->type != TOK_PIPE)
	{
		if (token->type >= TOK_REDIR_IN && token->type <= TOK_HEREDOC)
		{
			if (!token->next_token || token->next_token->type != TOK_WORD)
				return (-1);
			if (token->type != TOK_HEREDOC)
			{
				if (check_fd_access(token, garbage, env_list) == -1)
					return (-1);
			}
			token = token->next_token->next_token;
		}
		else
			token = token->next_token;
	}
	return (0);
}

void	handle_fd(t_token *token, t_grabe_col **garbage, t_command *cmd,
				t_env *env_list)
{
	if (validate_redirections(token, garbage, env_list) == -1)
	{
		cmd->redirection_error = 1;
		return ;
	}
	set_redirection_files(token, garbage, cmd, env_list);
}
