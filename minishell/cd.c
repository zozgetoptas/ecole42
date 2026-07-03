/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/11 16:26:15 by ztoptas           #+#    #+#             */
/*   Updated: 2026/05/17 12:31:38 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <string.h>
#include <limits.h>
#include <unistd.h>

static char	*resolve_path(t_command *cmd, t_env **env_list)
{
	char	*path;
	char	*val;

	path = cmd->command_args[1];
	if (!path)
	{
		val = find_env_value(*env_list, "HOME");
		if (!val)
			cd_error(NULL, "HOME not set");
		return (val);
	}
	if (ft_strcmp(path, "-") == 0)
	{
		val = find_env_value(*env_list, "OLDPWD");
		if (!val)
			cd_error(NULL, "OLDPWD not set");
		return (val);
	}
	return (path);
}

void	get_old_pwd(char *prev, t_env *env_list)
{
	char	*pwd_env;

	if (getcwd(prev, PATH_MAX_SIZE))
		return ;
	pwd_env = find_env_value(env_list, "PWD");
	if (pwd_env)
		ft_strncpy(prev, pwd_env, PATH_MAX_SIZE - 1);
	else
		prev[0] = '\0';
}

int	my_cd(t_command *command, t_env **env_list)
{
	char	*path;

	if (command->command_args[1] != NULL && command->command_args[2] != NULL)
	{
		cd_error(NULL, "too many arguments");
		return (1);
	}
	path = resolve_path(command, env_list);
	if (!path)
		return (1);
	return (execute_chdir_and_update(path, env_list));
}
