/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cozcelik <cozcelik@student.42kocaeli.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/11 16:12:20 by ztoptas           #+#    #+#             */
/*   Updated: 2026/05/09 15:28:46 by cozcelik         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <unistd.h>

static int	is_n_option(char *arg)
{
	int	i;

	if (!arg || arg[0] != '-' || arg[1] != 'n')
		return (0);
	i = 1;
	while (arg[i])
	{
		if (arg[i] != 'n')
			return (0);
		i++;
	}
	return (1);
}

int	my_echo(t_command *command)
{
	int	newline;
	int	i;

	newline = 1;
	i = 1;
	while (command->command_args[i] && is_n_option(command->command_args[i]))
	{
		newline = 0;
		i++;
	}
	while (command->command_args[i])
	{
		write(1, command->command_args[i], ft_strlen(command->command_args[i]));
		if (command->command_args[i + 1])
			write(1, " ", 1);
		i++;
	}
	if (newline)
		write(1, "\n", 1);
	return (0);
}
