/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rprasopk <rprasopk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/17 19:02:06 by rprasopk          #+#    #+#             */
/*   Updated: 2026/10/17 19:02:06 by rprasopk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <limits.h>
# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/time.h>
# include <unistd.h>

# define START_DELAY_MS 100

# define MSG_FORK "has taken a fork"
# define MSG_EAT "is eating"
# define MSG_SLEEP "is sleeping"
# define MSG_THINK "is thinking"
# define MSG_DIED "died"
# define MSG_USAGE "Usage: ./philo number_of_philosophers time_to_die \
time_to_eat time_to_sleep [number_of_times_each_philosopher_must_eat]\n\
All arguments must be positive integers (at most 2147483647).\n"
# define MSG_INIT "Error: could not set up the simulation\n"
# define MSG_THREAD "Error: could not create a thread\n"

typedef struct s_table
{
	int				n_philos;
	long			time_to_die;
	long			time_to_eat;
	long			time_to_sleep;
	long			time_to_think;
	int				must_eat;
	long			start_time;
	int				stop;
	pthread_mutex_t	stop_lock;
	pthread_mutex_t	print_lock;
	pthread_mutex_t	*forks;
	struct s_philo	*philos;
	int				stop_lock_ready;
	int				print_lock_ready;
	int				forks_ready;
	int				philos_ready;
}	t_table;

typedef struct s_philo
{
	int				id;
	int				meals_eaten;
	long			last_meal;
	pthread_t		thread;
	pthread_mutex_t	meal_lock;
	pthread_mutex_t	*first_fork;
	pthread_mutex_t	*second_fork;
	t_table			*table;
}	t_philo;

int		parse_args(int argc, char **argv, t_table *table);

int		init_table(t_table *table);

int		start_simulation(t_table *table);
void	*philo_routine(void *arg);

void	philo_eat(t_philo *philo);
void	philo_sleep(t_philo *philo);
void	philo_think(t_philo *philo);

void	monitor(t_table *table);

long	get_time_ms(void);
int		is_stopped(t_table *table);
void	set_stop(t_table *table);
void	precise_sleep(t_table *table, long duration_ms);
void	print_status(t_philo *philo, const char *msg);

void	join_philos(t_table *table, int count);
void	cleanup_table(t_table *table);
int		print_error(const char *msg);

#endif
