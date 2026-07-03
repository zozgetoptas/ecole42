/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   command_executing.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/09 11:19:56 by ztoptas           #+#    #+#             */
/*   Updated: 2026/05/09 11:19:56 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <unistd.h>
#include <stdlib.h>

void	close_fds(t_command *command)
{
	if (command->input_fd > 2)
		close(command->input_fd);
	if (command->output_fd > 2)
		close(command->output_fd);
}

int	is_builtin(char *cmd_name)
{
	if (!cmd_name || cmd_name[0] == '\0')
		return (0);
	if (ft_strcmp(cmd_name, "echo") == 0)
		return (1);
	else if (ft_strcmp(cmd_name, "cd") == 0)
		return (1);
	else if (ft_strcmp(cmd_name, "pwd") == 0)
		return (1);
	else if (ft_strcmp(cmd_name, "export") == 0)
		return (1);
	else if (ft_strcmp(cmd_name, "unset") == 0)
		return (1);
	else if (ft_strcmp(cmd_name, "env") == 0)
		return (1);
	else if (ft_strcmp(cmd_name, "exit") == 0)
		return (1);
	return (0);
}

static char	*search_path(char **dirs, char *cmd, t_grabe_col **garbage)
{
	char	*full_path;
	int		i;

	i = 0;
	while (dirs[i])
	{
		full_path = ft_strjoin(ft_strjoin(dirs[i], "/", garbage), cmd, garbage);
		if (full_path && access(full_path, X_OK) == 0)
			return (full_path);
		i++;
	}
	return (NULL);
}

char	*find_command_path(char *command, char **envp, t_grabe_col **garbage)
{
	int		env_i;
	char	**dirs;

	if (ft_strchr(command, '/') != NULL && access(command, X_OK) == 0)
		return (ft_strdup(command, garbage));
	env_i = 0;
	while (envp[env_i] && ft_strncmp(envp[env_i], "PATH=", 5) != 0)
		env_i++;
	if (!envp[env_i])
		return (NULL);
	dirs = ft_split(envp[env_i] + 5, ':', garbage);
	if (!dirs)
		return (NULL);
	return (search_path(dirs, command, garbage));
}
