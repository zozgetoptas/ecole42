/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd_utils.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/16 06:52:51 by ztoptas           #+#    #+#             */
/*   Updated: 2026/05/17 12:30:42 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <stdlib.h>
#include <limits.h>
#include <unistd.h>
#include <string.h>

static void	update_env(t_env **env_list, const char *key,
		const char *value)
{
	t_env	*curr;

	if (!env_list || !*env_list)
		return ;
	curr = find_env_node(*env_list, key);
	if (curr && ft_strcmp(curr->key, key) == 0)
	{
		update_existing_env(curr, value);
		return ;
	}
	curr = *env_list;
	while (curr && curr->next_env)
		curr = curr->next_env;
	if (curr)
		add_new_env_node(curr, key, value);
}

int	update_pwd_env(char *path, char *prev, char *curr, t_env **env_list)
{
	if (!getcwd(curr, PATH_MAX_SIZE))
	{
		build_pwd_from_old(curr, prev, path);
		cd_error("error retrieving current directory: "
			"getcwd: cannot access parent directories", NULL);
	}
	update_env(env_list, "OLDPWD", prev);
	update_env(env_list, "PWD", curr);
	return (0);
}

int	execute_chdir_and_update(char *path, t_env **env_list)
{
	char	*prev;
	char	*curr;
	int		result;

	result = 1;
	prev = malloc(PATH_MAX_SIZE);
	curr = malloc(PATH_MAX_SIZE);
	if (prev && curr)
	{
		get_old_pwd(prev, *env_list);
		if (chdir(path) == -1)
			cd_error(path, NULL);
		else
			result = update_pwd_env(path, prev, curr, env_list);
	}
	free(prev);
	free(curr);
	return (result);
}

char	*find_env_value(t_env *env_list, const char *key)
{
	t_env	*current;

	current = env_list;
	while (current)
	{
		if (ft_strcmp(current->key, key) == 0)
			return (current->key_value);
		current = current->next_env;
	}
	return (NULL);
}
