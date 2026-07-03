/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_add.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/11 10:32:52 by ztoptas           #+#    #+#             */
/*   Updated: 2026/05/16 01:10:12 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <stddef.h>

void	ft_add_token(t_token **tokens, char *value,
	t_token_type type, t_grabe_col **garbage)
{
	t_token	*new_token;
	t_token	*temp;

	new_token = ft_malloc(sizeof(t_token), garbage);
	new_token->value = value;
	new_token->type = type;
	new_token->next_token = NULL;
	new_token->prev_token = NULL;
	if (*tokens == NULL)
	{
		*tokens = new_token;
	}
	else
	{
		temp = *tokens;
		while (temp->next_token != NULL)
			temp = temp->next_token;
		temp->next_token = new_token;
		new_token->prev_token = temp;
	}
}
