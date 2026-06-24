/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alusnia <alusnia@student.42Warsaw.pl>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/04 14:16:47 by alusnia           #+#    #+#             */
/*   Updated: 2025/12/22 11:54:21 by alusnia          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILOSOPHERS_H
# define PHILOSOPHERS_H
# include <stdio.h>
# include <unistd.h>
# include <stdlib.h>
# include <string.h>
# include <pthread.h>
# include <sys/time.h>

typedef enum e_status_change_enum
{
	STANDARD,
	LOCK_AND_CHANGE,
	CHANGE_AND_RELEASE,
	CHANGE
}	t_status_change_enum;

typedef enum e_status_enum
{
	INITIALIZING,
	ALL_ALIVE,
	FORK,
	SLEEPING,
	EATING,
	THINKING,
	STARVATION,
	FINISHED,
	ERROR
}	t_status_enum;

typedef struct s_system
{
	pthread_mutex_t	log_mutex;
	pthread_mutex_t	lock;
	t_status_enum	status;
}	t_system;

typedef struct s_settings
{
	unsigned int	n_philo;
	unsigned int	n_full_philo;
	unsigned int	ms_to_die;
	unsigned int	ms_to_eat;
	unsigned int	ms_to_sleep;
	unsigned int	n_of_eat;
	long long		start_time;
}	t_settings;

typedef struct s_philo
{
	unsigned int	index;
	unsigned int	n_of_eat;
	long long		ts_last_meal;
	pthread_mutex_t	*left_fork;
	pthread_mutex_t	my_fork;
	pthread_mutex_t	lock;
	t_settings		*settings;
	t_system		*system;
}	t_philo;

typedef struct s_data
{
	pthread_t		*philo_threads;
	t_settings		*settings;
	t_system		*system;
	t_philo			**philos;
	unsigned int	init_philos;
}	t_data;

//core/monitor.c----------------------------------------------------------------
void			monitor(t_data *data);

//core/printer.c----------------------------------------------------------------
int				export_log(const unsigned int index, t_system *system,
					const t_status_enum status, long long start_time);

//core/utils.c------------------------------------------------------------------
void			set_status(t_system *system, t_status_enum new_status,
					t_status_change_enum type);

//core/utils.c-----------------------------------------------------------------
int				ft_atoui(const char *nptr, unsigned int *x);

//time_utils.c------------------------------------------------------------------
long long		export_time(void);
void			ft_usleep(unsigned long long sleep_time);

//printer.c---------------------------------------------------------------------
void			commit_death(const unsigned int index, t_system *system,
					long long start_time);

//clean.c-----------------------------------------------------------------------
void			clean(t_data *data);

//core/init.c-------------------------------------------------------------------
int				init_data(t_data *data, const int argc, char **argv);

//philo/core.c------------------------------------------------------------------
void			philo_wait_for_start(void *entity);

//philo/init.c------------------------------------------------------------------
unsigned int	init_philos(t_philo **philos, t_settings *settings,
					t_system *system, pthread_t *threads);

//philo/actions.c---------------------------------------------------------------
void			philo_nap(unsigned int nap_time);
int				philo_sleep(t_philo *philo);
int				philo_think(t_philo *philo);
int				philo_eat(t_philo *philo);

//philo/utils.c-----------------------------------------------------------------
int				take_forks(const t_philo *philo, pthread_mutex_t *first,
					pthread_mutex_t *second);
void			give_forks_back(pthread_mutex_t *first,
					pthread_mutex_t *second);

#endif