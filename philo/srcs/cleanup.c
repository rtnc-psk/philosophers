/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rprasopk <rprasopk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/17 19:02:06 by rprasopk          #+#    #+#             */
/*   Updated: 2026/10/17 19:02:06 by rprasopk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	join_philos(t_table *table, int count)
{
	int	i;

	i = 0;
	while (i < count)
	{
		pthread_join(table->philos[i].thread, NULL);
		i++;
	}
}

static void	destroy_mutexes(t_table *table)
{
	int	i;

	i = 0;
	while (i < table->forks_ready)
	{
		pthread_mutex_destroy(&table->forks[i]);
		i++;
	}
	i = 0;
	while (i < table->philos_ready)
	{
		pthread_mutex_destroy(&table->philos[i].meal_lock);
		i++;
	}
	if (table->print_lock_ready)
		pthread_mutex_destroy(&table->print_lock);
	if (table->stop_lock_ready)
		pthread_mutex_destroy(&table->stop_lock);
}

void	cleanup_table(t_table *table)
{
	destroy_mutexes(table);
	free(table->forks);
	free(table->philos);
	table->forks = NULL;
	table->philos = NULL;
}

static size_t	str_len(const char *str)
{
	size_t	len;

	len = 0;
	while (str[len])
		len++;
	return (len);
}

int	print_error(const char *msg)
{
	write(STDERR_FILENO, msg, str_len(msg));
	return (1);
}
