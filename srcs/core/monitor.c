/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alusnia <alusnia@student.42Warsaw.pl>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/19 16:19:25 by alusnia           #+#    #+#             */
/*   Updated: 2026/06/24 11:50:45 by alusnia          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

static int	check_timestamp(const long long ts_last_meal,
							const long long ms_to_die)
{
	return (ts_last_meal + ms_to_die < export_time());
}

static int	check_philos(t_settings *settings, t_philo **philos,
							t_system *system)
{
	unsigned int	i;
	unsigned int	fed_philos;

	i = 0;
	fed_philos = 0;
	while (i < settings->n_philo)
	{
		pthread_mutex_lock(&philos[i]->lock);
		if (check_timestamp(philos[i]->ts_last_meal,
				settings->ms_to_die * 1000))
		{
			pthread_mutex_unlock(&philos[i]->lock);
			return (commit_death(i + 1, system, settings->start_time), 1);
		}
		if (settings->n_of_eat)
			fed_philos += philos[i]->n_of_eat == settings->n_of_eat;
		pthread_mutex_unlock(&philos[i]->lock);
		i++;
	}
	if (settings->n_of_eat && fed_philos == settings->n_philo)
		return (set_status(system, FINISHED, STANDARD), 1);
	return (0);
}

void	monitor(t_data *data)
{
	while (1)
	{
		if (export_time() >= data->settings->start_time)
			break ;
		ft_usleep(500);
	}
	while (1)
	{
		if (check_philos(data->settings, data->philos, data->system))
			break ;
		usleep(500);
	}
}
