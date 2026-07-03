/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   process_input.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/09 12:33:30 by cozcelik          #+#    #+#             */
/*   Updated: 2026/05/17 14:20:47 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <unistd.h>
#include <readline/readline.h>
#include <readline/history.h>
#include <stdlib.h>

char	*edit_str(char *str)
{
	int	i;
	int	j;
	int	in_dquote;
	int	in_squote;

	i = 0;
	j = 0;
	in_dquote = 0;
	in_squote = 0;
	while (str[i])
	{
		if (str[i] == '\'' && !in_dquote)
			in_squote = !in_squote;
		else if (str[i] == '\"' && !in_squote)
			in_dquote = !in_dquote;
		else
			str[j++] = str[i];
		i++;
	}
	str[j] = '\0';
	return (str);
}

t_command	*remove_quotes(t_command *command)
{
	t_command	*temp;
	int			i;

	temp = command;
	while (temp != NULL)
	{
		i = 0;
		while (temp->command_args[i] != NULL)
		{
			temp->command_args[i] = edit_str(temp->command_args[i]);
			i++;
		}
		temp = temp->next_command;
	}
	return (command);
}

int	handle_input_signals(char *input, t_env *env_list)
{
	if (g_signal == SIGINT)
	{
		if (env_list)
			env_list->exit_status = 130;
		if (input && input[0] != '\0')
			g_signal = 0;
		else
		{
			if (input)
				free(input);
			rl_on_new_line();
			return (1);
		}
	}
	return (0);
}

t_command	*tokenize_and_history(char *input, t_grabe_col **garbage,
				t_env *env_list)
{
	char		*copy;
	t_command	*cmd;
	t_token		*tokens;

	add_history(input);
	copy = ft_strdup(input, garbage);
	free(input);
	if (is_true(copy) == 1)
	{
		write(2, "Minishell: syntax error near unmatched quote\n", 45);
		return (NULL);
	}
	tokens = lexer(copy, garbage, env_list);
	cmd = parser(tokens, garbage, env_list);
	if (!cmd)
		return (NULL);
	cmd = expander(cmd, env_list, garbage);
	update_command_args_with_split(cmd, garbage);
	return (remove_quotes(cmd));
}

t_command	*process_input(t_grabe_col **garbage,
				t_env *env_list)
{
	char	*input;

	while (1)
	{
		g_signal = 0;
		input = readline("minishell$ ");
		if (!input)
		{
			clear_garbage_collector(garbage);
			free_env_list(env_list);
			exit(0);
		}
		if (handle_input_signals(input, env_list))
			return (NULL);
		g_signal = 0;
		if (input[0] == '\0' || is_only_space(input))
		{
			set_env_value(&env_list, "_", "]");
			free(input);
			continue ;
		}
		return (tokenize_and_history(input, garbage, env_list));
	}
}
