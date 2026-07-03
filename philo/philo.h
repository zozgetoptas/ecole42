/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/01 09:03:53 by ztoptas           #+#    #+#             */
/*   Updated: 2026/06/01 09:03:54 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <pthread.h>

typedef struct s_table	t_table;

typedef struct s_philosopher
{
	int					id;
	long long			last_meal_time;
	int					meals_eaten;
	pthread_mutex_t		*left_fork;
	pthread_mutex_t		*right_fork;
	pthread_t			thread;
	t_table				*table;
}	t_philosopher;

typedef struct s_table
{
	int					num_philosophers;
	long long			time_to_die;
	long long			time_to_eat;
	long long			time_to_sleep;
	int					meals_limit;
	long long			start_time;
	int					someone_died;
	t_philosopher		*philosophers;
	pthread_mutex_t		*forks;
	pthread_mutex_t		dead_lock;
	pthread_mutex_t		write_lock;
	pthread_mutex_t		meal_lock;
}	t_table;

int				parse_args(int argc, char **argv, t_table *table);
int				init_table(t_table *table);
void			cleanup_table(t_table *table);
void			*philosopher_routine(void *arg);
void			*monitor_routine(void *arg);
long long		get_time_ms(void);
void			print_state(t_table *table, int id, const char *state);
int				is_simulation_finished(t_table *table);
void			philo_sleep(long long duration, t_table *table);
int				start_simulation(t_table *table, pthread_t *monitor);
void			stop_simulation(t_table *table, pthread_t monitor);
int				check_full(t_table *table);
int				is_philo_dead(t_table *table, int i);
int				take_forks(t_philosopher *philo);
int				philo_eat(t_philosopher *philo, t_table *table);
void			think_extra(t_philosopher *philo);

#endif
