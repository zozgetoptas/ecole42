/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/01 09:03:48 by ztoptas           #+#    #+#             */
/*   Updated: 2026/06/01 09:03:49 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"
#include <stdio.h>
#include <string.h>

int	main(int argc, char **argv)
{
	t_table		table;
	pthread_t	monitor;

	memset(&table, 0, sizeof(t_table));
	if (!parse_args(argc, argv, &table))
	{
		printf("Error: Invalid arguments\n");
		return (1);
	}
	if (!init_table(&table))
	{
		printf("Error: Memory allocation or mutex initialization failed\n");
		return (1);
	}
	if (!start_simulation(&table, &monitor))
	{
		printf("Error: Thread creation failed\n");
		cleanup_table(&table);
		return (1);
	}
	stop_simulation(&table, monitor);
	cleanup_table(&table);
	return (0);
}
