/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   core.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alusnia <alusnia@student.42Warsaw.pl>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/13 15:24:58 by alusnia           #+#    #+#             */
/*   Updated: 2026/06/24 13:40:57 by alusnia          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

static void	wait_until(long long start_time)
{
	long long		now;

	now = export_time();
	if (start_time > now)
		ft_usleep(start_time - now);
}

static int	correct_start(t_philo *philo, t_settings *settings,
							unsigned int total_philos)
{
	if (philo->index % 2 == 0)
	{
		ft_usleep(settings->ms_to_eat * 1000);
		if (philo_think(philo))
			return (1);
	}
	else if (philo->index == total_philos)
	{
		philo_nap((settings->ms_to_die - settings->ms_to_sleep) / 4);
		if (philo_think(philo))
			return (1);
	}
	else
		if (philo_think(philo))
			return (1);
	return (0);
}

static void	philo_start(t_philo *philo)
{
	if (correct_start(philo, philo->settings, philo->settings->n_philo))
		return ;
	while (1)
	{
		if (philo_eat(philo))
			return ;
		if (philo_sleep(philo))
			return ;
		if (philo_think(philo))
			return ;
	}
}

void	philo_wait_for_start(void *entity)
{
	t_philo	*philo;

	philo = (t_philo *)entity;
	while (1)
	{
		pthread_mutex_lock(&philo->system->lock);
		if (philo->system->status == ERROR)
		{
			pthread_mutex_unlock(&philo->system->lock);
			return ;
		}
		else if (philo->system->status == ALL_ALIVE)
		{
			pthread_mutex_unlock(&philo->system->lock);
			wait_until(philo->settings->start_time);
			break ;
		}
		else
			pthread_mutex_unlock(&philo->system->lock);
		usleep(100);
	}
	philo_start(philo);
}
