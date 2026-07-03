/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/11 16:26:37 by ztoptas           #+#    #+#             */
/*   Updated: 2026/05/17 11:28:40 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <unistd.h>     // getcwd, write
#include <limits.h>     // PATH_MAX
#include <errno.h>      // errno
#include <string.h>     // strerror

int	my_pwd(t_env *env_list, t_grabe_col **garbage)
{
	char	*cwd;
	char	*pwd_env;

	cwd = ft_malloc(sizeof(char) * PATH_MAX_SIZE, garbage);
	if (!getcwd(cwd, PATH_MAX_SIZE))
	{
		pwd_env = find_env_value(env_list, "PWD");
		if (pwd_env)
		{
			write(1, pwd_env, ft_strlen(pwd_env));
			write(1, "\n", 1);
			return (0);
		}
		write(2, "minishell: pwd: ", 16);
		write(2, strerror(errno), ft_strlen(strerror(errno)));
		write(2, "\n", 1);
		return (1);
	}
	write(1, cwd, ft_strlen(cwd));
	write(1, "\n", 1);
	return (0);
}
