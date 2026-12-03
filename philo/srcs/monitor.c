/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rprasopk <rprasopk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/17 19:02:06 by rprasopk          #+#    #+#             */
/*   Updated: 2026/10/17 19:02:06 by rprasopk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	has_starved(t_philo *philo)
{
	long	last_meal;

	pthread_mutex_lock(&philo->meal_lock);
	last_meal = philo->last_meal;
	pthread_mutex_unlock(&philo->meal_lock);
	return (get_time_ms() - last_meal > philo->table->time_to_die);
}

static void	announce_death(t_philo *philo)
{
	t_table	*table;

	table = philo->table;
	pthread_mutex_lock(&table->print_lock);
	set_stop(table);
	printf("%ld %d %s\n", get_time_ms() - table->start_time,
		philo->id, MSG_DIED);
	pthread_mutex_unlock(&table->print_lock);
}

static int	all_ate_enough(t_table *table)
{
	int	i;
	int	meals;

	if (table->must_eat < 0)
		return (0);
	i = 0;
	while (i < table->n_philos)
	{
		pthread_mutex_lock(&table->philos[i].meal_lock);
		meals = table->philos[i].meals_eaten;
		pthread_mutex_unlock(&table->philos[i].meal_lock);
		if (meals < table->must_eat)
			return (0);
		i++;
	}
	return (1);
}

void	monitor(t_table *table)
{
	int	i;

	while (1)
	{
		i = 0;
		while (i < table->n_philos)
		{
			if (has_starved(&table->philos[i]))
			{
				announce_death(&table->philos[i]);
				return ;
			}
			i++;
		}
		if (all_ate_enough(table))
		{
			set_stop(table);
			return ;
		}
		usleep(500);
	}
}
