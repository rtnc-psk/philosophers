/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rprasopk <rprasopk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/17 19:02:06 by rprasopk          #+#    #+#             */
/*   Updated: 2026/10/17 19:02:06 by rprasopk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	init_forks(t_table *table)
{
	while (table->forks_ready < table->n_philos)
	{
		if (pthread_mutex_init(&table->forks[table->forks_ready], NULL) != 0)
			return (0);
		table->forks_ready++;
	}
	return (1);
}

static void	assign_forks(t_philo *philo, int index)
{
	t_table	*table;
	int		left;
	int		right;

	table = philo->table;
	left = index;
	right = (index + 1) % table->n_philos;
	if (left < right)
	{
		philo->first_fork = &table->forks[left];
		philo->second_fork = &table->forks[right];
	}
	else
	{
		philo->first_fork = &table->forks[right];
		philo->second_fork = &table->forks[left];
	}
}

static int	init_philos(t_table *table)
{
	t_philo	*philo;

	while (table->philos_ready < table->n_philos)
	{
		philo = &table->philos[table->philos_ready];
		philo->id = table->philos_ready + 1;
		philo->meals_eaten = 0;
		philo->last_meal = 0;
		philo->table = table;
		assign_forks(philo, table->philos_ready);
		if (pthread_mutex_init(&philo->meal_lock, NULL) != 0)
			return (0);
		table->philos_ready++;
	}
	return (1);
}

int	init_table(t_table *table)
{
	if (pthread_mutex_init(&table->stop_lock, NULL) != 0)
		return (0);
	table->stop_lock_ready = 1;
	if (pthread_mutex_init(&table->print_lock, NULL) != 0)
		return (0);
	table->print_lock_ready = 1;
	table->forks = malloc(sizeof(pthread_mutex_t) * table->n_philos);
	table->philos = malloc(sizeof(t_philo) * table->n_philos);
	if (!table->forks || !table->philos)
		return (0);
	if (!init_forks(table))
		return (0);
	return (init_philos(table));
}
