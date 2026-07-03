/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/09 12:27:13 by cozcelik          #+#    #+#             */
/*   Updated: 2026/05/17 08:34:34 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <unistd.h>

static int	handle_operator(char *input, int *i, t_token **tokens,
		t_grabe_col **garbage)
{
	if (input[*i] == '|')
		ft_add_token(tokens, ft_substr(input, *i, 1, garbage),
			TOK_PIPE, garbage);
	else if (input[*i] == '<' && input[*i + 1] == '<')
		ft_add_token(tokens, ft_substr(input, *i, 2, garbage),
			TOK_HEREDOC, garbage);
	else if (input[*i] == '<')
		ft_add_token(tokens, ft_substr(input, *i, 1, garbage),
			TOK_REDIR_IN, garbage);
	else if (input[*i] == '>' && input[*i + 1] == '>')
		ft_add_token(tokens, ft_substr(input, *i, 2, garbage),
			TOK_APPEND, garbage);
	else if (input[*i] == '>')
		ft_add_token(tokens, ft_substr(input, *i, 1, garbage),
			TOK_REDIR_OUT, garbage);
	else
		return (0);
	if ((input[*i] == '<' && input[*i + 1] == '<')
		|| (input[*i] == '>' && input[*i + 1] == '>'))
		*i += 2;
	else
		*i += 1;
	return (1);
}

static void	handle_word(char *input, int *i, t_token **tokens,
		t_grabe_col **garbage)
{
	int		start;
	char	quote_type;

	start = *i;
	quote_type = 0;
	while (input[*i])
	{
		if (!quote_type && (input[*i] == '\'' || input[*i] == '"'))
			quote_type = input[*i];
		else if (quote_type && input[*i] == quote_type)
			quote_type = 0;
		if (!quote_type && (input[*i] == ' ' || input[*i] == '|'
				|| input[*i] == '<' || input[*i] == '>'))
			break ;
		(*i)++;
	}
	ft_add_token(tokens, ft_substr(input, start, *i - start, garbage),
		TOK_WORD, garbage);
}

t_token	*tokenize(char *input, t_grabe_col **garbage)
{
	int		i;
	t_token	*tokens;

	tokens = NULL;
	i = 0;
	while (input[i] != '\0')
	{
		while (input[i] == ' ')
			i++;
		if (input[i] == '\0')
			break ;
		if (!handle_operator(input, &i, &tokens, garbage))
			handle_word(input, &i, &tokens, garbage);
	}
	return (tokens);
}

int	pipe_syntax(t_token *tokens, t_env *env_list)
{
	t_token	*temp;

	temp = tokens;
	while (temp)
	{
		if (temp->type == TOK_PIPE)
		{
			if (temp->prev_token == NULL || temp->next_token == NULL
				|| temp->next_token->type == TOK_PIPE)
			{
				write(2, "minishell: syntax error near unexpected token `|'\n",
					51);
				if (env_list)
					env_list->exit_status = 2;
				return (1);
			}
		}
		temp = temp->next_token;
	}
	return (0);
}

t_token	*lexer(char *input, t_grabe_col **garbage, t_env *env_list)
{
	t_token	*tokens;

	tokens = tokenize(input, garbage);
	if (syntax_error(tokens, env_list) == 1)
		return (NULL);
	return (tokens);
}
