/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rprasopk <rprasopk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/17 19:02:06 by rprasopk          #+#    #+#             */
/*   Updated: 2026/10/17 19:02:06 by rprasopk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	is_digit_string(const char *str)
{
	int	i;

	i = 0;
	if (str[i] == '+')
		i++;
	if (str[i] == '\0')
		return (0);
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
			return (0);
		i++;
	}
	return (1);
}

static int	parse_positive(const char *str, long *value)
{
	long	result;
	int		i;

	if (!is_digit_string(str))
		return (0);
	result = 0;
	i = 0;
	if (str[i] == '+')
		i++;
	while (str[i])
	{
		result = result * 10 + (str[i] - '0');
		if (result > INT_MAX)
			return (0);
		i++;
	}
	if (result == 0)
		return (0);
	*value = result;
	return (1);
}

static void	set_think_time(t_table *table)
{
	table->time_to_think = 0;
	if (table->n_philos % 2 == 1)
		table->time_to_think = table->time_to_eat * 2 - table->time_to_sleep;
	if (table->time_to_think < 0)
		table->time_to_think = 0;
}

int	parse_args(int argc, char **argv, t_table *table)
{
	long	values[5];
	int		i;

	if (argc != 5 && argc != 6)
		return (0);
	values[4] = -1;
	i = 1;
	while (i < argc)
	{
		if (!parse_positive(argv[i], &values[i - 1]))
			return (0);
		i++;
	}
	table->n_philos = values[0];
	table->time_to_die = values[1];
	table->time_to_eat = values[2];
	table->time_to_sleep = values[3];
	table->must_eat = values[4];
	set_think_time(table);
	return (1);
}
