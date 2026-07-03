/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/01 09:03:37 by ztoptas           #+#    #+#             */
/*   Updated: 2026/06/01 09:03:38 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"
#include <stdio.h>
#include <sys/time.h>

int	check_full(t_table *table)
{
	int	i;
	int	all_full;

	if (table->meals_limit == -1)
		return (0);
	all_full = 1;
	i = -1;
	while (++i < table->num_philosophers)
	{
		pthread_mutex_lock(&table->meal_lock);
		if (table->philosophers[i].meals_eaten < table->meals_limit)
			all_full = 0;
		pthread_mutex_unlock(&table->meal_lock);
	}
	if (all_full)
	{
		pthread_mutex_lock(&table->dead_lock);
		table->someone_died = 1;
		pthread_mutex_unlock(&table->dead_lock);
		return (1);
	}
	return (0);
}

int	is_philo_dead(t_table *table, int i)
{
	long long	now;

	pthread_mutex_lock(&table->meal_lock);
	now = get_time_ms();
	if (now - table->philosophers[i].last_meal_time >= table->time_to_die)
	{
		pthread_mutex_lock(&table->dead_lock);
		table->someone_died = 1;
		pthread_mutex_unlock(&table->dead_lock);
		pthread_mutex_lock(&table->write_lock);
		printf("%lld %d died\n", now - table->start_time,
			table->philosophers[i].id);
		pthread_mutex_unlock(&table->write_lock);
		pthread_mutex_unlock(&table->meal_lock);
		return (1);
	}
	pthread_mutex_unlock(&table->meal_lock);
	return (0);
}

long long	get_time_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return ((tv.tv_sec * 1000) + (tv.tv_usec / 1000));
}
