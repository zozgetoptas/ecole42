/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_calc.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/16 07:22:00 by ztoptas           #+#    #+#             */
/*   Updated: 2026/05/16 07:22:18 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	get_numlen(int n)
{
	int		len;
	long	num;

	num = n;
	len = 0;
	if (num <= 0)
		len = 1;
	if (num < 0)
		num = -num;
	while (num > 0)
	{
		len++;
		num /= 10;
	}
	return (len);
}

static void	handle_dollar(char *str, int *i, int *len, t_env *env)
{
	int	start;

	(*i)++;
	if (str[*i] == '?')
	{
		*len += get_numlen(env->exit_status);
		(*i)++;
	}
	else if (str[*i] == '0')
	{
		*len += 9;
		(*i)++;
	}
	else if (ft_isalnum(str[*i]) || str[*i] == '_')
	{
		start = *i;
		while (str[*i] && (ft_isalnum(str[*i]) || str[*i] == '_'))
			(*i)++;
		*len += get_env_val_len(&str[start], *i - start, env);
	}
	else
		(*len)++;
}

int	cal_total_len(char *str, t_env *env_list)
{
	return (cal_total_len_heredoc(str, env_list, 0));
}

int	cal_total_len_heredoc(char *str, t_env *env_list, int is_heredoc)
{
	int	len;
	int	i;
	int	in_squote;
	int	in_dquote;

	len = 0;
	i = 0;
	in_squote = 0;
	in_dquote = 0;
	while (str[i])
	{
		if (str[i] == '$' && str[i + 1] != '\0' && (is_heredoc == 1
				|| in_squote == 0))
			handle_dollar(str, &i, &len, env_list);
		else
		{
			if (is_heredoc == 0)
				toggle_quotes(str[i], &in_squote, &in_dquote);
			len++;
			i++;
		}
	}
	return (len);
}

int	get_env_val_len(char *var_name, int name_len, t_env *env_list)
{
	while (env_list)
	{
		if (ft_strncmp(env_list->key, var_name, name_len) == 0
			&& env_list->key[name_len] == '\0')
		{
			if (env_list->key_value)
				return (ft_strlen(env_list->key_value));
			return (0);
		}
		env_list = env_list->next_env;
	}
	return (0);
}
