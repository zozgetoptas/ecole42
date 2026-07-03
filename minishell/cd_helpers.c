/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd_helpers.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/11 10:04:41 by ztoptas           #+#    #+#             */
/*   Updated: 2026/05/17 12:29:43 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <limits.h>
#include <string.h>

void	add_new_env_node(t_env *last_node, const char *key,
		const char *value)
{
	t_env	*new_node;

	new_node = malloc(sizeof(t_env));
	if (!new_node)
		return ;
	new_node->key = env_strdup(key);
	if (!new_node->key)
	{
		free(new_node);
		return ;
	}
	new_node->key_value = env_strdup(value);
	if (!new_node->key_value)
	{
		free(new_node->key);
		free(new_node);
		return ;
	}
	new_node->next_env = NULL;
	last_node->next_env = new_node;
}

void	build_pwd_from_old(char *curr, const char *prev, const char *path)
{
	int	len;

	if (path[0] == '/')
	{
		ft_strncpy(curr, path, PATH_MAX_SIZE - 1);
		curr[PATH_MAX_SIZE - 1] = '\0';
		return ;
	}
	ft_strncpy(curr, prev, PATH_MAX_SIZE - 1);
	curr[PATH_MAX_SIZE - 1] = '\0';
	if (ft_strcmp(path, "..") == 0)
	{
		len = (int)ft_strlen(curr);
		while (len > 1 && curr[len - 1] != '/')
			len--;
		if (len > 1)
			curr[len - 1] = '\0';
		else
			curr[1] = '\0';
	}
}

void	update_existing_env(t_env *node, const char *value)
{
	char	*new_val;

	new_val = env_strdup(value);
	if (!new_val)
		return ;
	free(node->key_value);
	node->key_value = new_val;
}

void	cd_error(const char *arg, const char *msg)
{
	write(2, "minishell: cd: ", 15);
	if (arg)
	{
		write(2, arg, ft_strlen(arg));
		write(2, ": ", 2);
	}
	if (msg)
		write(2, msg, ft_strlen(msg));
	else
		write(2, strerror(errno), ft_strlen(strerror(errno)));
	write(2, "\n", 1);
}

t_env	*find_env_node(t_env *env_list, const char *key)
{
	t_env	*curr;

	curr = env_list;
	while (curr && ft_strcmp(curr->key, key) != 0)
		curr = curr->next_env;
	return (curr);
}
