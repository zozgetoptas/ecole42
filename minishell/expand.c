/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/06 15:17:20 by cozcelik          #+#    #+#             */
/*   Updated: 2026/05/16 07:21:46 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include "minishell.h"

void	handle_special_vars(char **strs, int *idx, t_env *env,
		t_grabe_col **gb)
{
	int		k;
	char	*exit_str;
	char	*sh_name;

	sh_name = "minishell";
	if (strs[0][idx[0]] == '?')
	{
		exit_str = ft_itoa_gc(env->exit_status, gb);
		k = 0;
		while (exit_str && exit_str[k])
			strs[1][(idx[1])++] = exit_str[k++];
		idx[0]++;
	}
	else if (strs[0][idx[0]] == '0')
	{
		k = 0;
		while (sh_name[k])
			strs[1][(idx[1])++] = sh_name[k++];
		idx[0]++;
	}
}

void	process_dollar(char **strs, int *idx, t_env *env,
		t_grabe_col **gb)
{
	int	start;

	idx[0]++;
	if (strs[0][idx[0]] == '?' || strs[0][idx[0]] == '0')
		handle_special_vars(strs, idx, env, gb);
	else if (ft_isalnum(strs[0][idx[0]]) || strs[0][idx[0]] == '_')
	{
		start = idx[0];
		while (strs[0][idx[0]] && (ft_isalnum(strs[0][idx[0]])
				|| strs[0][idx[0]] == '_'))
			idx[0]++;
		idx[1] += copy_env_val(&strs[1][idx[1]], &strs[0][start],
				idx[0] - start, env);
	}
	else
		strs[1][(idx[1])++] = '$';
}

char	*expand(char *str, t_env *env_list, t_grabe_col **garbage)
{
	return (expand_heredoc(str, env_list, garbage, 0));
}

char	*expand_heredoc(char *str, t_env *env_list, t_grabe_col **garbage,
		int is_heredoc)
{
	int		*idx;
	int		in_squote;
	int		in_dquote;
	char	**strs;
	int		len;

	len = cal_total_len_heredoc(str, env_list, is_heredoc);
	in_squote = 0;
	in_dquote = 0;
	idx = ft_malloc(sizeof(int) * 2, garbage);
	strs = init_expand_vars(str, idx, len, garbage);
	while (str[idx[0]])
	{
		if (is_heredoc == 0)
			toggle_quotes(str[idx[0]], &in_squote, &in_dquote);
		if (str[idx[0]] == '$' && str[idx[0] + 1] != '\0'
			&& (is_heredoc == 1 || in_squote == 0))
			process_dollar(strs, idx, env_list, garbage);
		else
			strs[1][(idx[1])++] = str[(idx[0])++];
	}
	strs[1][idx[1]] = '\0';
	return (strs[1]);
}

t_command	*expander(t_command *command, t_env *env_list,
						t_grabe_col **garbage)
{
	t_command	*temp;
	int			i;

	temp = command;
	if (command == NULL)
		return (NULL);
	while (temp != NULL)
	{
		i = 0;
		while (temp->command_args[i] != NULL)
		{
			temp->command_args[i] = expand(temp->command_args[i],
					env_list, garbage);
			i++;
		}
		temp = temp->next_command;
	}
	return (command);
}
