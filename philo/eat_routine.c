/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   eat_routine.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/01 09:03:42 by ztoptas           #+#    #+#             */
/*   Updated: 2026/06/01 09:18:24 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"
#include <unistd.h>

static void	even_forks(t_philosopher *philo)
{
	pthread_mutex_lock(philo->right_fork);
	print_state(philo->table, philo->id, "has taken a fork");
	pthread_mutex_lock(philo->left_fork);
	print_state(philo->table, philo->id, "has taken a fork");
}

static void	odd_forks(t_philosopher *philo)
{
	pthread_mutex_lock(philo->left_fork);
	print_state(philo->table, philo->id, "has taken a fork");
	pthread_mutex_lock(philo->right_fork);
	print_state(philo->table, philo->id, "has taken a fork");
}

static void	perform_eating(t_philosopher *philo, t_table *table)
{
	philo->last_meal_time = get_time_ms();
	pthread_mutex_unlock(&table->meal_lock);
	print_state(table, philo->id, "is eating");
	pthread_mutex_lock(&table->meal_lock);
	philo->meals_eaten++;
	pthread_mutex_unlock(&table->meal_lock);
	philo_sleep(table->time_to_eat, table);
}

int	take_forks(t_philosopher *philo)
{
	if (is_simulation_finished(philo->table))
		return (0);
	if (philo->table->num_philosophers == 1)
	{
		pthread_mutex_lock(philo->left_fork);
		print_state(philo->table, philo->id, "has taken a fork");
		philo_sleep(philo->table->time_to_die, philo->table);
		pthread_mutex_unlock(philo->left_fork);
		return (0);
	}
	if (philo->id % 2 == 0)
		even_forks(philo);
	else
		odd_forks(philo);
	if (is_simulation_finished(philo->table))
	{
		pthread_mutex_unlock(philo->left_fork);
		pthread_mutex_unlock(philo->right_fork);
		return (0);
	}
	return (1);
}

int	philo_eat(t_philosopher *philo, t_table *table)
{
	if (is_simulation_finished(table))
	{
		pthread_mutex_unlock(philo->left_fork);
		pthread_mutex_unlock(philo->right_fork);
		return (0);
	}
	pthread_mutex_lock(&table->meal_lock);
	if (get_time_ms() - philo->last_meal_time >= table->time_to_die)
	{
		pthread_mutex_unlock(&table->meal_lock);
		pthread_mutex_unlock(philo->left_fork);
		pthread_mutex_unlock(philo->right_fork);
		usleep(100);
		return (0);
	}
	perform_eating(philo, table);
	if (is_simulation_finished(table))
	{
		pthread_mutex_unlock(philo->left_fork);
		pthread_mutex_unlock(philo->right_fork);
		return (0);
	}
	pthread_mutex_unlock(philo->left_fork);
	pthread_mutex_unlock(philo->right_fork);
	return (1);
}
