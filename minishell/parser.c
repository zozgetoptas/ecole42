/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/09 12:44:00 by cozcelik          #+#    #+#             */
/*   Updated: 2026/05/17 09:20:33 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <fcntl.h>
#include <unistd.h>

void	add_cmd_args(t_token *temp, t_grabe_col **garbage, t_command *cmd)
{
	int	i;
	int	count;

	count = get_args_count(temp);
	cmd->command_args = ft_malloc(sizeof(char *) * (count + 1), garbage);
	if (!cmd->command_args)
		return ;
	i = 0;
	while (temp && temp->type != TOK_PIPE)
	{
		if (temp->type == TOK_WORD)
			cmd->command_args[i++] = ft_strdup(temp->value, garbage);
		else if (temp->type >= TOK_REDIR_IN && temp->type <= TOK_HEREDOC)
		{
			if (temp->next_token)
				temp = temp->next_token;
		}
		temp = temp->next_token;
	}
	cmd->command_args[i] = NULL;
	if (cmd->command_args[0])
		cmd->command_name = cmd->command_args[0];
}

static void	handle_file_redir(t_token *tok, t_command *cmd, t_env *env,
		t_grabe_col **gbg)
{
	char	*exp;
	char	*f;

	exp = expand(tok->next_token->value, env, gbg);
	if (!exp)
		return ;
	f = edit_str(exp);
	if (tok->type == TOK_REDIR_IN)
		cmd->input_filename = ft_strdup(f, gbg);
	else
	{
		cmd->output_filename = ft_strdup(f, gbg);
		cmd->output_append_mode = (tok->type == TOK_APPEND);
	}
}

static int	setup_heredoc(t_token *tok, t_command *cmd, t_grabe_col **gbg,
		t_env *env)
{
	char	*str;

	str = ft_strdup(tok->next_token->value, gbg);
	cmd->has_quotes = has_quote(tok->next_token->value);
	if (heredoc_with_fork(edit_str(str), cmd, gbg, env) == -1)
	{
		cmd->redirection_error = 1;
		return (-1);
	}
	return (0);
}

void	set_redirection_files(t_token *token, t_grabe_col **garbage,
		t_command *cmd, t_env *env_list)
{
	while (token && token->type != TOK_PIPE)
	{
		if (token->type == TOK_REDIR_IN || token->type == TOK_APPEND
			|| token->type == TOK_REDIR_OUT)
		{
			handle_file_redir(token, cmd, env_list, garbage);
			token = token->next_token->next_token;
		}
		else if (token->type == TOK_HEREDOC && token->next_token
			&& token->next_token->type == TOK_WORD)
		{
			if (setup_heredoc(token, cmd, garbage, env_list) == -1)
				return ;
			token = token->next_token->next_token;
		}
		else
			token = token->next_token;
	}
}

t_command	*parser(t_token *tokens, t_grabe_col **garbage, t_env *env_list)
{
	t_command	*head;
	t_command	*curr_cmd;

	if (!tokens)
		return (NULL);
	head = init_command(garbage);
	if (!head)
		return (NULL);
	curr_cmd = head;
	while (tokens)
	{
		add_cmd_args(tokens, garbage, curr_cmd);
		handle_fd(tokens, garbage, curr_cmd, env_list);
		tokens = move_to_next_pipe(tokens);
		if (!tokens || tokens->type != TOK_PIPE)
			break ;
		curr_cmd->is_pipe = 1;
		curr_cmd->next_command = init_command(garbage);
		curr_cmd = curr_cmd->next_command;
		tokens = tokens->next_token;
	}
	if (head->command_name == NULL)
		return (NULL);
	return (head);
}
