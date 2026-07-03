/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/09 12:32:56 by cozcelik          #+#    #+#             */
/*   Updated: 2026/05/16 01:09:31 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <stddef.h>

int	get_args_count(t_token *temp)
{
	int	i;

	i = 0;
	while (temp && temp->type != TOK_PIPE)
	{
		if (temp->type == TOK_WORD)
		{
			i++;
			temp = temp->next_token;
		}
		else if (temp->type >= TOK_REDIR_IN && temp->type <= TOK_HEREDOC)
		{
			if (temp->next_token)
				temp = temp->next_token->next_token;
			else
				temp = temp->next_token;
		}
		else
			temp = temp->next_token;
	}
	return (i);
}

t_token	*move_to_next_pipe(t_token *token)
{
	while (token && token->type != TOK_PIPE)
		token = token->next_token;
	return (token);
}

t_command	*init_command(t_grabe_col **garbage)
{
	t_command	*cmd;

	cmd = ft_malloc(sizeof(t_command), garbage);
	if (!cmd)
		return (NULL);
	cmd->command_name = NULL;
	cmd->command_args = NULL;
	cmd->input_fd = -1;
	cmd->output_fd = -1;
	cmd->input_filename = NULL;
	cmd->output_filename = NULL;
	cmd->output_append_mode = 0;
	cmd->next_command = NULL;
	cmd->redirection_error = 0;
	cmd->is_heredoc = 0;
	cmd->heredoc_line = NULL;
	cmd->is_pipe = 0;
	cmd->has_quotes = 0;
	return (cmd);
}
