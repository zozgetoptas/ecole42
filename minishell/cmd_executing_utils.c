/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd_executing_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/16 07:14:39 by ztoptas           #+#    #+#             */
/*   Updated: 2026/05/16 07:14:44 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <unistd.h>

static void	fill_new_args(t_command *command, char **new_args)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	while (command->command_args[i])
	{
		if (command->command_args[i][0] != '\0')
			new_args[j++] = command->command_args[i];
		i++;
	}
	new_args[j] = NULL;
	command->command_args = new_args;
	command->command_name = command->command_args[0];
}

void	clean_empty_args(t_command *command, t_grabe_col **garbage)
{
	int		i;
	int		count;
	char	**new_args;

	if (!command->command_args)
		return ;
	i = 0;
	count = 0;
	while (command->command_args[i])
	{
		if (command->command_args[i][0] != '\0')
			count++;
		i++;
	}
	if (count == 0)
	{
		command->command_name = NULL;
		return ;
	}
	new_args = ft_malloc(sizeof(char *) * (count + 1), garbage);
	if (new_args)
		fill_new_args(command, new_args);
}
