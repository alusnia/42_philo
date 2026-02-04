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

#ifndef PHILO_H
# define PHILO_H
# include <stdio.h>
# include <unistd.h>
# include <stdlib.h>
# include <string.h>
# include <pthread.h>
# include <sys/time.h>

typedef struct s_philo
{
	unsigned int	index;
	unsigned int	n_of_eat;
	unsigned int	time_offset;
	unsigned int	ts_eat;
	pthread_mutex_t	grab_fork;
	pthread_mutex_t	fork;
	struct s_philo	*next;
	struct s_philo	*prev;
}	t_philo;


typedef struct s_data
{
	unsigned int	n_philo;
	unsigned int	n_full_philo;
	unsigned int	ms_to_die;
	unsigned int	ms_to_eat;
	unsigned int	ms_to_sleep;
	unsigned int	n_of_eat;
	unsigned int	dead_philo;
	struct timeval	start;
	t_philo			*philo_list;
}	t_data;

//philo_utils-------------------------------------------------------------------
int	ft_atoui(const char *nptr, unsigned int *x);
int	ft_usleep(__useconds_t sec, t_data *data, t_philo *philo);

#endif