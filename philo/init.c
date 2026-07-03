/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/01 09:03:45 by ztoptas           #+#    #+#             */
/*   Updated: 2026/06/01 09:03:46 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"
#include <stdlib.h>

static int	init_philosophers(t_table *table)
{
	int	i;

	i = 0;
	while (i < table->num_philosophers)
	{
		table->philosophers[i].id = i + 1;
		table->philosophers[i].last_meal_time = table->start_time;
		table->philosophers[i].meals_eaten = 0;
		table->philosophers[i].table = table;
		table->philosophers[i].left_fork = &table->forks[i];
		table->philosophers[i].right_fork = &table->forks[(i + 1)
			% table->num_philosophers];
		i++;
	}
	return (1);
}

static int	init_mutexes(t_table *table)
{
	int	i;

	i = 0;
	while (i < table->num_philosophers)
	{
		if (pthread_mutex_init(&table->forks[i], NULL) != 0)
			return (0);
		i++;
	}
	if (pthread_mutex_init(&table->dead_lock, NULL) != 0
		|| pthread_mutex_init(&table->write_lock, NULL) != 0
		|| pthread_mutex_init(&table->meal_lock, NULL) != 0)
		return (0);
	return (1);
}

int	init_table(t_table *table)
{
	table->philosophers = malloc(sizeof(t_philosopher)
			* table->num_philosophers);
	if (!table->philosophers)
		return (0);
	table->forks = malloc(sizeof(pthread_mutex_t) * table->num_philosophers);
	if (!table->forks)
	{
		free(table->philosophers);
		return (0);
	}
	table->start_time = get_time_ms();
	table->someone_died = 0;
	if (!init_mutexes(table) || !init_philosophers(table))
		return (0);
	return (1);
}
