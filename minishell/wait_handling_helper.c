/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wait_handling_helper.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/31 14:35:43 by ztoptas           #+#    #+#             */
/*   Updated: 2026/05/16 04:19:04 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <unistd.h>
#include <stdlib.h>
#include <signal.h>

void	setup_child_signals(void)
{
	signal(SIGINT, SIG_DFL);
	signal(SIGQUIT, SIG_DFL);
	signal(SIGTERM, SIG_DFL);
}

void	execute_builtin_child(t_command *cmd, t_env **env_list,
	t_grabe_col **garbage)
{
	int	exit_status;

	signal(SIGPIPE, SIG_IGN);
	exit_status = execute_builtin(cmd, env_list, garbage);
	if (exit_status == -1)
		exit_status = 1;
	clear_garbage_collector(garbage);
	free_env_list(*env_list);
	exit(exit_status);
}

void	execute_external_child(t_command *cmd, t_env **env_list, char **envp,
	t_grabe_col **garbage)
{
	char	**new_envp;
	int		exit_status;

	new_envp = create_env_arr(*env_list, garbage);
	if (!new_envp)
		new_envp = envp;
	exit_status = execute_external(cmd, env_list, new_envp, garbage);
	clear_garbage_collector(garbage);
	free_env_list(*env_list);
	exit(exit_status);
}
