/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alusnia <alusnia@student.42Warsaw.pl>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/24 10:31:29 by alusnia           #+#    #+#             */
/*   Updated: 2026/06/24 13:37:47 by alusnia          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

static unsigned int	init_mutexes(t_philo **philo)
{
	if (pthread_mutex_init(&(*philo)->my_fork, NULL))
		return (1);
	if (pthread_mutex_init(&(*philo)->lock, NULL))
		return (pthread_mutex_destroy(&(*philo)->my_fork), 1);
	return (0);
}

static void	assign_structs(t_philo *philo, t_settings *settings,
							t_system *system, pthread_mutex_t *prev_mutex)
{
	philo->left_fork = prev_mutex;
	philo->system = system;
	philo->settings = settings;
}

unsigned int	init_philos(t_philo **philos, t_settings *settings,
							t_system *system, pthread_t *threads)
{
	pthread_mutex_t	*prev_mutex;
	unsigned int	i;

	i = 0;
	prev_mutex = NULL;
	while (i < settings->n_philo)
	{
		philos[i] = malloc(sizeof(t_philo));
		if (!philos[i])
			return (set_status(system, ERROR, CHANGE_AND_RELEASE), i);
		memset(philos[i], 0, sizeof(t_philo));
		philos[i]->index = i + 1;
		assign_structs(philos[i], settings, system, prev_mutex);
		if (init_mutexes(&philos[i]))
			return (set_status(system, ERROR, CHANGE_AND_RELEASE), i);
		prev_mutex = &(philos[i]->my_fork);
		if (pthread_create(&threads[philos[i]->index - 1], NULL,
				(void*)philo_wait_for_start, (void *)philos[i]))
			return (set_status(system, ERROR, CHANGE_AND_RELEASE), i + 1);
		i++;
	}
	if (settings->n_philo != 1)
		philos[0]->left_fork = prev_mutex;
	return (i);
}
