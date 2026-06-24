/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_actions.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alusnia <alusnia@student.42Warsaw.pl>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/08 07:36:34 by alusnia           #+#    #+#             */
/*   Updated: 2026/06/24 13:43:21 by alusnia          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

void	philo_nap(unsigned int nap_time)
{
	if (nap_time == 0)
		nap_time = 1;
	ft_usleep(nap_time * 1000);
}

int	philo_sleep(t_philo *philo)
{
	int	ret;

	ret = export_log(philo->index, philo->system, SLEEPING,
			philo->settings->start_time);
	if (!ret)
		ft_usleep(philo->settings->ms_to_sleep * 1000);
	return (ret);
}

int	philo_think(t_philo *philo)
{
	int	ret;

	if (export_log(philo->index, philo->system, THINKING,
			philo->settings->start_time))
		return (1);
	if (philo->settings->n_philo % 2 == 1 && philo->index % 2 == 1)
		ft_usleep(500);
	if (philo->index % 2 == 1)
		ret = take_forks(philo, &philo->my_fork, philo->left_fork);
	else
		ret = take_forks(philo, philo->left_fork, &philo->my_fork);
	return (ret);
}

int	philo_eat(t_philo *philo)
{
	long long	now;

	now = export_time();
	if (now >= philo->ts_last_meal + philo->settings->ms_to_die * 1000)
		return (give_forks_back(philo->left_fork, &philo->my_fork), 1);
	pthread_mutex_lock(&philo->lock);
	philo->ts_last_meal = now;
	pthread_mutex_unlock(&philo->lock);
	if (export_log(philo->index, philo->system, EATING,
			philo->settings->start_time))
		return (give_forks_back(philo->left_fork, &philo->my_fork), 1);
	ft_usleep(philo->settings->ms_to_eat * 1000);
	if (philo->index % 2 == 1)
		give_forks_back(philo->left_fork, &philo->my_fork);
	else
		give_forks_back(&philo->my_fork, philo->left_fork);
	pthread_mutex_lock(&philo->lock);
	philo->n_of_eat++;
	pthread_mutex_unlock(&philo->lock);
	if (philo->n_of_eat == philo->settings->n_of_eat)
		return (1);
	return (0);
}
