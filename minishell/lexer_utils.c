/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cozcelik <cozcelik@student.42kocaeli.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/06 15:17:20 by cozcelik          #+#    #+#             */
/*   Updated: 2026/05/09 12:36:41 by cozcelik         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <unistd.h>

int	is_only_space(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] != ' ' && str[i] != '\t' && str[i] != '\n')
			return (0);
		i++;
	}
	return (1);
}

int	is_true(char *str)
{
	int	i;
	int	in_dquote;
	int	in_squote;

	in_dquote = 0;
	in_squote = 0;
	i = 0;
	while (str[i])
	{
		if (in_squote == 0 && in_dquote == 0 && str[i] == '\'')
			in_squote = 1;
		else if (in_squote == 1 && str[i] == '\'')
			in_squote = 0;
		else if (in_squote == 0 && in_dquote == 0 && str[i] == '\"')
			in_dquote = 1;
		else if (in_dquote == 1 && str[i] == '\"')
			in_dquote = 0;
		i++;
	}
	return (in_dquote || in_squote);
}

int	get_matrix_len(char **matrix)
{
	int	i;

	i = 0;
	while (matrix && matrix[i])
		i++;
	return (i);
}

int	fd_syntax(t_token *tokens, t_env *env_list)
{
	t_token	*temp;

	temp = tokens;
	while (temp)
	{
		if (temp->type >= TOK_REDIR_IN && temp->type <= TOK_HEREDOC)
		{
			if (!temp->next_token)
			{
				write(2, "syntax error near unexpected token `newline'\n", 46);
				if (env_list)
					env_list->exit_status = 2;
				return (1);
			}
			if (temp->next_token->type != TOK_WORD)
			{
				write(2, "syntax error near unexpected token `newline'\n", 46);
				if (env_list)
					env_list->exit_status = 2;
				return (1);
			}
		}
		temp = temp->next_token;
	}
	return (0);
}

int	syntax_error(t_token *tokens, t_env *env_list)
{
	if (pipe_syntax(tokens, env_list) == 1)
		return (1);
	if (fd_syntax(tokens, env_list) == 1)
		return (1);
	return (0);
}
