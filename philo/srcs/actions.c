/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   actions.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rprasopk <rprasopk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/17 19:02:06 by rprasopk          #+#    #+#             */
/*   Updated: 2026/10/17 19:02:06 by rprasopk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	take_forks(t_philo *philo)
{
	pthread_mutex_lock(philo->first_fork);
	print_status(philo, MSG_FORK);
	pthread_mutex_lock(philo->second_fork);
	print_status(philo, MSG_FORK);
}

static void	put_forks(t_philo *philo)
{
	pthread_mutex_unlock(philo->second_fork);
	pthread_mutex_unlock(philo->first_fork);
}

void	philo_eat(t_philo *philo)
{
	take_forks(philo);
	pthread_mutex_lock(&philo->meal_lock);
	philo->last_meal = get_time_ms();
	pthread_mutex_unlock(&philo->meal_lock);
	print_status(philo, MSG_EAT);
	precise_sleep(philo->table, philo->table->time_to_eat);
	pthread_mutex_lock(&philo->meal_lock);
	philo->meals_eaten++;
	pthread_mutex_unlock(&philo->meal_lock);
	put_forks(philo);
}

void	philo_sleep(t_philo *philo)
{
	print_status(philo, MSG_SLEEP);
	precise_sleep(philo->table, philo->table->time_to_sleep);
}

void	philo_think(t_philo *philo)
{
	print_status(philo, MSG_THINK);
	precise_sleep(philo->table, philo->table->time_to_think);
}
