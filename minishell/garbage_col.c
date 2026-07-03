/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   garbage_col.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/09 12:25:37 by cozcelik          #+#    #+#             */
/*   Updated: 2026/05/16 01:03:52 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <stdlib.h>
#include <unistd.h>

void	clear_garbage_collector(t_grabe_col **garbage)
{
	t_grabe_col	*current;
	t_grabe_col	*next;

	current = *garbage;
	while (current)
	{
		next = current->next;
		if (current->ptr)
			free(current->ptr);
		if (current)
			free(current);
		current = next;
	}
	*garbage = NULL;
}

void	add_garbage_collector(void *ptr, t_grabe_col **garbage)
{
	t_grabe_col	*new_node;

	new_node = (t_grabe_col *)malloc(sizeof(t_grabe_col));
	if (!new_node)
	{
		write(2, "Memory allocation failed\n", 26);
		clear_garbage_collector(garbage);
		exit(1);
	}
	if (*garbage == NULL)
	{
		*garbage = new_node;
		new_node->next = NULL;
	}
	else
	{
		new_node->next = *garbage;
		*garbage = new_node;
	}
	new_node->ptr = ptr;
}

void	*ft_malloc(size_t size, t_grabe_col **garbage)
{
	void	*ptr;

	ptr = malloc(size);
	if (!ptr)
	{
		write(2, "Memory allocation failed\n", 26);
		clear_garbage_collector(garbage);
		exit(1);
	}
	add_garbage_collector(ptr, garbage);
	return (ptr);
}
