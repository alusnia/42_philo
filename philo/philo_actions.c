/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_actions.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alusnia <alusnia@student.42Warsaw.pl>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/08 07:36:34 by alusnia           #+#    #+#             */
/*   Updated: 2025/12/22 09:52:13 by alusnia          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	p_die(t_philo *philo)
{
	struct timeval	ts;

	gettimeofday(&ts, NULL);
	printf("%d %lu died\n", philo->index, ts.tv_usec);
	exit(0);
}

static int	ft_usleep_philo(__useconds_t sec, t_data *data, t_philo *philo)
{
	struct timeval	start;
	struct timeval	end;
	unsigned int	temp;

	gettimeofday(&start, NULL);
	while (1)
	{
		gettimeofday(&end, NULL);
		temp = end.tv_usec;
		if (temp <= philo->ts_eat)
			temp += 1000000;
		if (temp - philo->ts_eat >= data->ms_to_die)
			p_die(philo);
		temp -= start.tv_usec;
		if (temp >= sec)
			break ;
	}
	return (0);
}

static void	p_eat(t_data *data, t_philo *philo)
{
	struct timeval	ts;
	
	gettimeofday(&ts, NULL);
	printf("%d %lu is eating\n", philo->index, ts.tv_usec);
	ft_usleep_philo(data->ms_to_eat, data, philo);
	philo->ts_eat = ts.tv_usec;
	pthread_mutex_unlock(&(philo->fork));
	pthread_mutex_unlock(&(philo->prev->fork));
	pthread_mutex_unlock(&(philo->grab_fork));
}

static void	p_sleep(t_data *data, t_philo *philo)
{
	struct timeval	ts;
	
	gettimeofday(&ts, NULL);
	printf("%d %lu is sleeping\n", philo->index, ts.tv_usec);
	ft_usleep_philo(data->ms_to_sleep, data, philo);
}

static void	p_think(t_data *data, t_philo *philo)
{
	struct timeval	ts;
	long			temp;

	gettimeofday(&ts, NULL);
	printf("%d %lu is thinking\n", philo->index, ts.tv_usec);
	pthread_mutex_lock(&(philo->grab_fork));
	pthread_mutex_lock(&(philo->prev->fork));
	gettimeofday(&ts, NULL);
	temp = ts.tv_usec;
	if (temp <= philo->ts_eat)
		temp += 1000000;
	if (temp - philo->ts_eat >= data->ms_to_die)
		p_die(philo);
	pthread_mutex_lock(&(philo->fork));
	gettimeofday(&ts, NULL);
	temp = ts.tv_usec;
	if (temp <= philo->ts_eat)
		temp += 1000000;
	if (temp - philo->ts_eat >= data->ms_to_die)
		p_die(philo);
}

void	p_live(t_data **data, t_philo *philo)
{
	ft_usleep_philo(philo->time_offset, *data, philo);
	while ((*data)->n_full_philo != (*data)->n_philo && !(*data)->dead_philo)
	{
		p_eat(*data, philo);
		if (philo->n_of_eat == (*data)->n_of_eat)
			(*data)->n_full_philo++;
		p_sleep(*data, philo);
		p_think(*data, philo);
	}
}

