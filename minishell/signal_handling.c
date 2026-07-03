/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signal_handling.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/09 13:36:06 by cozcelik          #+#    #+#             */
/*   Updated: 2026/05/11 17:45:18 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <signal.h>
#include <unistd.h>
#include <readline/readline.h>

volatile sig_atomic_t	g_signal = 0;

void	signal_handler_prompt(int sig)
{
	if (g_signal < 0)
		g_signal = -sig;
	else
		g_signal = sig;
	if (sig == SIGINT)
	{
		write(1, "\n", 1);
		if (g_signal > 0)
		{
			rl_on_new_line();
			rl_replace_line("", 0);
			rl_redisplay();
		}
	}
}

void	setup_signal_prompt(void)
{
	signal(SIGINT, signal_handler_prompt);
	signal(SIGQUIT, SIG_IGN);
}
