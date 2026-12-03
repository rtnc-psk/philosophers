/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rprasopk <rprasopk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/17 19:02:06 by rprasopk          #+#    #+#             */
/*   Updated: 2026/10/17 19:02:06 by rprasopk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

long	get_time_ms(void)
{
	struct timeval	now;

	gettimeofday(&now, NULL);
	return (now.tv_sec * 1000L + now.tv_usec / 1000);
}

int	is_stopped(t_table *table)
{
	int	stopped;

	pthread_mutex_lock(&table->stop_lock);
	stopped = table->stop;
	pthread_mutex_unlock(&table->stop_lock);
	return (stopped);
}

void	set_stop(t_table *table)
{
	pthread_mutex_lock(&table->stop_lock);
	table->stop = 1;
	pthread_mutex_unlock(&table->stop_lock);
}

void	precise_sleep(t_table *table, long duration_ms)
{
	long	end;
	long	remaining;

	end = get_time_ms() + duration_ms;
	remaining = duration_ms;
	while (remaining > 0 && !is_stopped(table))
	{
		if (remaining > 10)
			usleep(5000);
		else
			usleep(500);
		remaining = end - get_time_ms();
	}
}

void	print_status(t_philo *philo, const char *msg)
{
	t_table	*table;

	table = philo->table;
	pthread_mutex_lock(&table->print_lock);
	if (!is_stopped(table))
		printf("%ld %d %s\n", get_time_ms() - table->start_time,
			philo->id, msg);
	pthread_mutex_unlock(&table->print_lock);
}
