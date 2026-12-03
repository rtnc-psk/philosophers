/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rprasopk <rprasopk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/17 19:02:06 by rprasopk          #+#    #+#             */
/*   Updated: 2026/10/17 19:02:06 by rprasopk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	*lonely_philo(t_philo *philo)
{
	pthread_mutex_lock(philo->first_fork);
	print_status(philo, MSG_FORK);
	while (!is_stopped(philo->table))
		usleep(500);
	pthread_mutex_unlock(philo->first_fork);
	return (NULL);
}

static void	wait_for_start(t_table *table)
{
	pthread_mutex_lock(&table->print_lock);
	pthread_mutex_unlock(&table->print_lock);
	while (get_time_ms() < table->start_time)
		usleep(100);
}

void	*philo_routine(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	wait_for_start(philo->table);
	if (philo->first_fork == philo->second_fork)
		return (lonely_philo(philo));
	if (philo->id % 2 == 0)
	{
		print_status(philo, MSG_THINK);
		precise_sleep(philo->table, philo->table->time_to_eat / 2);
	}
	while (!is_stopped(philo->table))
	{
		philo_eat(philo);
		philo_sleep(philo);
		philo_think(philo);
	}
	return (NULL);
}

static void	set_start_time(t_table *table)
{
	int	i;

	table->start_time = get_time_ms() + START_DELAY_MS;
	i = 0;
	while (i < table->n_philos)
	{
		table->philos[i].last_meal = table->start_time;
		i++;
	}
}

int	start_simulation(t_table *table)
{
	int	i;

	pthread_mutex_lock(&table->print_lock);
	i = 0;
	while (i < table->n_philos)
	{
		if (pthread_create(&table->philos[i].thread, NULL,
				philo_routine, &table->philos[i]) != 0)
		{
			set_stop(table);
			pthread_mutex_unlock(&table->print_lock);
			join_philos(table, i);
			return (0);
		}
		i++;
	}
	set_start_time(table);
	pthread_mutex_unlock(&table->print_lock);
	return (1);
}
