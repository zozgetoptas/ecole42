/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/01 09:03:51 by ztoptas           #+#    #+#             */
/*   Updated: 2026/06/01 09:03:52 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"
#include <stdio.h>

static long	ft_atoi(const char *str)
{
	int		sign;
	long	res;
	int		i;

	sign = 1;
	res = 0;
	i = 0;
	while (str[i] == ' ' || (str[i] >= 9 && str[i] <= 13))
		i++;
	if (str[i] == '+' || str[i] == '-')
	{
		if (str[i] == '-')
			sign = -1;
		i++;
	}
	while (str[i] >= '0' && str[i] <= '9')
	{
		res = res * 10 + (str[i] - '0');
		i++;
	}
	return (sign * res);
}

static int	is_valid_number(const char *str)
{
	int	i;

	if (!str || str[0] == '\0')
		return (0);
	i = 0;
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
			return (0);
		i++;
	}
	return (1);
}

static void	print_usage(char *prog_name)
{
	printf("Usage: %s num_philosophers time_to_die ", prog_name);
	printf("time_to_eat time_to_sleep [meals_limit]\n");
}

static int	validate_values(t_table *table)
{
	if (table->num_philosophers <= 0)
		return (0);
	if (table->time_to_die <= 0 || table->time_to_eat <= 0)
		return (0);
	if (table->time_to_sleep <= 0)
		return (0);
	return (1);
}

int	parse_args(int argc, char **argv, t_table *table)
{
	int	i;

	if (argc != 5 && argc != 6)
		return (print_usage(argv[0]), 0);
	i = 1;
	while (i < argc)
	{
		if (!is_valid_number(argv[i]))
			return (0);
		i++;
	}
	table->num_philosophers = ft_atoi(argv[1]);
	table->time_to_die = ft_atoi(argv[2]);
	table->time_to_eat = ft_atoi(argv[3]);
	table->time_to_sleep = ft_atoi(argv[4]);
	table->meals_limit = -1;
	if (argc == 6)
		table->meals_limit = ft_atoi(argv[5]);
	return (validate_values(table));
}
