/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alusnia <alusnia@student.42Warsaw.pl>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/22 20:48:46 by alusnia           #+#    #+#             */
/*   Updated: 2026/06/24 11:53:46 by alusnia          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

void	give_forks_back(pthread_mutex_t *first, pthread_mutex_t *second)
{
	pthread_mutex_unlock(first);
	pthread_mutex_unlock(second);
}

int	take_forks(const t_philo *philo, pthread_mutex_t *first,
				pthread_mutex_t *second)
{
	pthread_mutex_lock(first);
	if (export_log(philo->index, philo->system, FORK,
			philo->settings->start_time) || !second)
		return (pthread_mutex_unlock(first), 1);
	pthread_mutex_lock(second);
	if (export_log(philo->index, philo->system, FORK,
			philo->settings->start_time))
		return (pthread_mutex_unlock(first), pthread_mutex_unlock(second), 1);
	return (0);
}
