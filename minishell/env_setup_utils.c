/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_setup_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/11 10:10:42 by ztoptas           #+#    #+#             */
/*   Updated: 2026/05/17 11:30:30 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <stdlib.h>
#include <unistd.h>

static void	process_env_var(char *env_string, t_env **env_list)
{
	char	*equal_sign;
	char	*key;
	int		key_len;

	equal_sign = ft_strchr(env_string, '=');
	if (equal_sign)
	{
		key_len = equal_sign - env_string;
		key = (char *)malloc(sizeof(char) * (key_len + 1));
		if (!key)
			return ;
		ft_strncpy(key, env_string, key_len);
		key[key_len] = '\0';
		env_add_back(env_list, create_env_node(key, equal_sign + 1));
		free(key);
	}
}

t_env	*init_env(char **envp, t_grabe_col **garbage)
{
	t_env	*env_list;
	int		i;
	char	*pwd;

	env_list = NULL;
	i = 0;
	while (envp[i])
	{
		process_env_var(envp[i], &env_list);
		i++;
	}
	update_shlvl(&env_list);
	env_add_back(&env_list, create_env_node("OLDPWD", NULL));
	if (find_env_node(env_list, "PWD") == NULL)
	{
		pwd = (char *)ft_malloc(PATH_MAX_SIZE, garbage);
		if (pwd && getcwd(pwd, PATH_MAX_SIZE))
			env_add_back(&env_list, create_env_node("PWD", pwd));
	}
	return (env_list);
}

static char	*get_lvl_str(int lvl)
{
	char	*str;
	int		tmp;
	int		len;

	len = 0;
	tmp = lvl;
	if (tmp == 0)
		len = 1;
	while (tmp)
	{
		len++;
		tmp /= 10;
	}
	str = malloc(len + 1);
	if (!str)
		return (NULL);
	str[len] = '\0';
	if (lvl == 0)
		str[0] = '0';
	while (lvl > 0)
	{
		str[--len] = (lvl % 10) + '0';
		lvl /= 10;
	}
	return (str);
}

void	update_shlvl(t_env **env_list)
{
	t_env	*curr;
	int		lvl;
	char	*new_val;

	curr = *env_list;
	while (curr)
	{
		if (ft_strlen(curr->key) == 5 && ft_strcmp(curr->key, "SHLVL") == 0)
		{
			lvl = 1;
			if (curr->key_value)
				lvl = ft_atoi(curr->key_value) + 1;
			if (lvl < 0)
				lvl = 0;
			new_val = get_lvl_str(lvl);
			if (!new_val)
				return ;
			if (curr->key_value)
				free(curr->key_value);
			curr->key_value = new_val;
			return ;
		}
		curr = curr->next_env;
	}
	env_add_back(env_list, create_env_node("SHLVL", "1"));
}
