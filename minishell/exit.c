/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/09 11:22:05 by ztoptas           #+#    #+#             */
/*   Updated: 2026/05/09 11:22:05 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <stdlib.h>
#include <unistd.h>
#include <limits.h>

static int	is_numeric_string(const char *str)
{
	int	i;

	if (!str || !str[0])
		return (0);
	i = 0;
	if (str[0] == '-' || str[0] == '+')
		i++;
	if (!str[i])
		return (0);
	while (str[i])
	{
		if (!ft_strchr("0123456789", str[i]))
			return (0);
		i++;
	}
	return (1);
}

static int	is_valid_exit_code(const char *str)
{
	long	num;
	int		i;

	i = 0;
	if (str[0] == '-' || str[0] == '+')
		i++;
	num = 0;
	while (str[i])
	{
		if (num > LONG_MAX / 10 || (num == LONG_MAX / 10
				&& (str[i] - '0') > LONG_MAX % 10))
			return (0);
		num = num * 10 + (str[i] - '0');
		i++;
	}
	return (1);
}

static int	handle_too_many_args(void)
{
	write(2, "minishell: exit: too many arguments\n", 37);
	return (1);
}

static int	handle_invalid_arg(const char *arg, t_grabe_col **garbage,
		t_env **env_list)
{
	write(1, "exit\n", 5);
	write(2, "minishell: exit: ", 17);
	write(2, arg, ft_strlen(arg));
	write(2, ": numeric argument required\n", 28);
	clear_garbage_collector(garbage);
	free_env_list(*env_list);
	exit(2);
	return (0);
}

int	my_exit(t_command *command, t_grabe_col **garbage, t_env **env_list)
{
	int	exit_code;

	exit_code = 0;
	if (command->command_args[1] != NULL)
	{
		if (!is_numeric_string(command->command_args[1]))
			return (handle_invalid_arg(command->command_args[1],
					garbage, env_list));
		if (!is_valid_exit_code(command->command_args[1]))
			return (handle_invalid_arg(command->command_args[1],
					garbage, env_list));
		if (command->command_args[2] != NULL)
			return (handle_too_many_args());
		exit_code = ft_atoi(command->command_args[1]);
		write(1, "exit\n", 5);
	}
	clear_garbage_collector(garbage);
	free_env_list(*env_list);
	exit(exit_code);
	return (0);
}
