/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   process_input_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/11 10:32:40 by ztoptas           #+#    #+#             */
/*   Updated: 2026/05/17 09:19:12 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <stddef.h>

int	has_unquoted_space(char *str)
{
	int	i;
	int	in_single_quote;
	int	in_double_quote;

	i = 0;
	in_single_quote = 0;
	in_double_quote = 0;
	if (!str)
		return (0);
	while (str[i])
	{
		if (str[i] == '\'' && !in_double_quote)
			in_single_quote = !in_single_quote;
		else if (str[i] == '\"' && !in_single_quote)
			in_double_quote = !in_double_quote;
		else if (str[i] == ' ' && !in_single_quote && !in_double_quote)
			return (1);
		i++;
	}
	return (0);
}

void	fill_new_args(t_command *cmd, char **new_args, t_grabe_col **garbage)
{
	int		i;
	int		j;
	int		new_i;
	char	**splitted;

	i = 0;
	new_i = 0;
	while (cmd->command_args[i])
	{
		if (has_unquoted_space(cmd->command_args[i]))
		{
			splitted = ft_split(cmd->command_args[i], ' ', garbage);
			j = 0;
			while (splitted && splitted[j])
			{
				new_args[new_i++] = ft_strdup(splitted[j], garbage);
				j++;
			}
		}
		else
			new_args[new_i++] = ft_strdup(cmd->command_args[i], garbage);
		i++;
	}
	new_args[new_i] = NULL;
}

int	get_total_new_args(t_command *cmd, t_grabe_col **garbage)
{
	int		i;
	int		total_new_args;
	char	**splitted;

	i = 0;
	total_new_args = 0;
	while (cmd->command_args[i])
	{
		if (has_unquoted_space(cmd->command_args[i]))
		{
			splitted = ft_split(cmd->command_args[i], ' ', garbage);
			total_new_args += get_matrix_len(splitted);
		}
		else
			total_new_args++;
		i++;
	}
	return (total_new_args);
}

void	update_command_args_with_split(t_command *cmd, t_grabe_col **garbage)
{
	int		total_new_args;
	char	**new_args;

	if (!cmd || !cmd->command_args)
		return ;
	total_new_args = get_total_new_args(cmd, garbage);
	new_args = ft_malloc(sizeof(char *) * (total_new_args + 1), garbage);
	fill_new_args(cmd, new_args, garbage);
	cmd->command_args = new_args;
}
