/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alusnia <alusnia@student.42Warsaw.pl>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/13 14:16:15 by alusnia           #+#    #+#             */
/*   Updated: 2026/06/24 11:51:35 by alusnia          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

static void	collect_and_clean_threads(pthread_t *philo_threads,
										const unsigned int num_threads)
{
	unsigned int	i;

	i = 0;
	if (!philo_threads)
		return ;
	while (i < num_threads)
	{
		if (philo_threads[i])
			pthread_join(philo_threads[i++], NULL);
		else
			break ;
	}
	free(philo_threads);
}

static void	clean_philos(t_philo **philos, const unsigned int n_philos,
							unsigned int init_philos)
{
	unsigned int	i;

	i = 0;
	if (!philos)
		return ;
	while (i < n_philos)
	{
		if (i < init_philos)
		{
			pthread_mutex_destroy(&philos[i]->my_fork);
			pthread_mutex_destroy(&philos[i]->lock);
		}
		free(philos[i]);
		if (i >= init_philos)
			break ;
		i++;
	}
	free(philos);
}

void	clean(t_data *data)
{
	collect_and_clean_threads(data->philo_threads, data->settings->n_philo);
	clean_philos(data->philos, data->settings->n_philo, data->init_philos);
	if (data->system)
		pthread_mutex_destroy(&data->system->lock);
}
