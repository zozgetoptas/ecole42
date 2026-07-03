/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simulation.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/01 09:03:56 by ztoptas           #+#    #+#             */
/*   Updated: 2026/06/01 09:03:57 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"
#include <unistd.h>

static int	philo_cycle(t_philosopher *philo, t_table *table)
{
	int	eaten;

	pthread_mutex_lock(&table->meal_lock);
	eaten = philo->meals_eaten;
	pthread_mutex_unlock(&table->meal_lock);
	if (table->meals_limit != -1 && eaten >= table->meals_limit)
		return (0);
	if (!take_forks(philo) || !philo_eat(philo, table))
		return (0);
	if (is_simulation_finished(table))
		return (0);
	print_state(table, philo->id, "is sleeping");
	philo_sleep(table->time_to_sleep, table);
	if (is_simulation_finished(table))
		return (0);
	print_state(table, philo->id, "is thinking");
	if (table->num_philosophers % 2 != 0)
		think_extra(philo);
	return (1);
}

void	*philosopher_routine(void *arg)
{
	t_philosopher	*philo;
	t_table			*table;

	philo = (t_philosopher *)arg;
	table = philo->table;
	if (philo->id % 2 == 0)
		philo_sleep(table->time_to_eat * 0.9, table);
	while (!is_simulation_finished(table))
	{
		if (!philo_cycle(philo, table))
			break ;
	}
	return (NULL);
}

void	*monitor_routine(void *arg)
{
	t_table	*table;
	int		i;

	table = (t_table *)arg;
	while (1)
	{
		i = -1;
		while (++i < table->num_philosophers)
		{
			if (is_philo_dead(table, i))
				return (NULL);
		}
		if (check_full(table))
			return (NULL);
		usleep(10);
	}
}

int	start_simulation(t_table *table, pthread_t *monitor)
{
	int	i;

	i = 0;
	while (i < table->num_philosophers)
	{
		if (pthread_create(&table->philosophers[i].thread, NULL,
				philosopher_routine, &table->philosophers[i]) != 0)
			return (0);
		i++;
	}
	if (pthread_create(monitor, NULL, monitor_routine, table) != 0)
		return (0);
	return (1);
}

void	stop_simulation(t_table *table, pthread_t monitor)
{
	int	i;

	i = 0;
	while (i < table->num_philosophers)
	{
		pthread_join(table->philosophers[i].thread, NULL);
		i++;
	}
	pthread_join(monitor, NULL);
}
