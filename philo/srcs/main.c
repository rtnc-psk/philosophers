/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rprasopk <rprasopk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/17 19:02:06 by rprasopk          #+#    #+#             */
/*   Updated: 2026/10/17 19:02:06 by rprasopk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	main(int argc, char **argv)
{
	t_table	table;

	memset(&table, 0, sizeof(t_table));
	if (!parse_args(argc, argv, &table))
		return (print_error(MSG_USAGE));
	if (!init_table(&table))
	{
		cleanup_table(&table);
		return (print_error(MSG_INIT));
	}
	if (!start_simulation(&table))
	{
		cleanup_table(&table);
		return (print_error(MSG_THREAD));
	}
	monitor(&table);
	join_philos(&table, table.n_philos);
	cleanup_table(&table);
	return (0);
}
