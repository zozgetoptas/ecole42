/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cozcelik <cozcelik@student.42kocaeli.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/12 15:15:17 by cozcelik          #+#    #+#             */
/*   Updated: 2026/02/12 15:15:17 by cozcelik         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <stddef.h>

static int	check_signal(t_env **env)
{
	if (g_signal == SIGINT)
	{
		g_signal = 0;
		if (*env)
			(*env)->exit_status = 130;
		return (1);
	}
	return (0);
}

static int	minishell_loop(char **envp, t_env **env, t_grabe_col **garbage)
{
	t_command	*cmd;
	int			last_status;

	last_status = 0;
	if (*env)
		(*env)->exit_status = 0;
	while (1)
	{
		cmd = process_input(garbage, *env);
		if (check_signal(env))
		{
			last_status = 130;
			continue ;
		}
		if (!cmd)
			continue ;
		last_status = executer(cmd, env, envp, garbage);
		if (*env)
			(*env)->exit_status = last_status;
		clear_garbage_collector(garbage);
	}
	clear_garbage_collector(garbage);
	free_env_list(*env);
	return (last_status);
}

int	main(int ac, char **av, char **envp)
{
	t_grabe_col	*garbage;
	t_env		*env;

	garbage = NULL;
	if (ac != 1)
		return (1);
	(void)av;
	env = init_env(envp, &garbage);
	setup_signal_prompt();
	return (minishell_loop(envp, &env, &garbage));
}
