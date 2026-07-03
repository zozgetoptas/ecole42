/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   state.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/01 09:03:59 by ztoptas           #+#    #+#             */
/*   Updated: 2026/06/01 09:04:00 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"
#include <stdio.h>
#include <stdlib.h>

void	print_state(t_table *table, int id, const char *state)
{
	pthread_mutex_lock(&table->write_lock);
	pthread_mutex_lock(&table->dead_lock);
	if (table->someone_died && state[0] != 'd')
	{
		pthread_mutex_unlock(&table->dead_lock);
		pthread_mutex_unlock(&table->write_lock);
		return ;
	}
	pthread_mutex_unlock(&table->dead_lock);
	printf("%lld %d %s\n", get_time_ms() - table->start_time, id, state);
	pthread_mutex_unlock(&table->write_lock);
}

int	is_simulation_finished(t_table *table)
{
	int	result;

	pthread_mutex_lock(&table->dead_lock);
	result = table->someone_died;
	pthread_mutex_unlock(&table->dead_lock);
	return (result);
}

void	cleanup_table(t_table *table)
{
	int	i;

	i = 0;
	while (i < table->num_philosophers)
	{
		pthread_mutex_destroy(&table->forks[i]);
		i++;
	}
	pthread_mutex_destroy(&table->dead_lock);
	pthread_mutex_destroy(&table->write_lock);
	pthread_mutex_destroy(&table->meal_lock);
	free(table->philosophers);
	free(table->forks);
}
