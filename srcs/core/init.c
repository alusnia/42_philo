/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alusnia <alusnia@student.42Warsaw.pl>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/22 17:32:37 by alusnia           #+#    #+#             */
/*   Updated: 2026/06/24 11:16:22 by alusnia          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

static void	finish_settings(t_philo **philos, t_settings *settings,
				unsigned int n_philo)
{
	long long		now;

	now = export_time();
	settings->start_time = now + (settings->n_philo * 5000);
	while (n_philo-- > 0)
		philos[n_philo]->ts_last_meal = settings->start_time;
}

static unsigned int	extract_args(t_settings *settings, int argc, char **argv)
{
	if (!ft_atoui(argv[1], &(settings->n_philo))
		|| !ft_atoui(argv[2], &(settings->ms_to_die))
		|| !ft_atoui(argv[3], &(settings->ms_to_eat))
		|| !ft_atoui(argv[4], &(settings->ms_to_sleep))
		|| (argc == 6 && !ft_atoui(argv[5], &(settings->n_of_eat))))
		return (1);
	return (0);
}

static unsigned int	make_philos(t_data *data)
{
	data->philos = malloc(data->settings->n_philo * sizeof(t_philo *));
	if (!data->philos)
		return (1);
	memset(data->philos, 0, data->settings->n_philo * sizeof(t_philo *));
	data->philo_threads = malloc(data->settings->n_philo * sizeof(pthread_t));
	if (!data->philo_threads)
		return (1);
	memset(data->philo_threads, 0, data->settings->n_philo * sizeof(pthread_t));
	data->init_philos = init_philos(data->philos, data->settings,
			data->system, data->philo_threads);
	if (data->init_philos != data->settings->n_philo)
		return (1);
	return (0);
}

int	init_data(t_data *data, const int argc, char **argv)
{
	data->system->status = INITIALIZING;
	if (pthread_mutex_init(&data->system->lock, NULL))
		return (data->system = NULL, 1);
	if (pthread_mutex_init(&data->system->log_mutex, NULL))
	{
		pthread_mutex_destroy(&data->system->lock);
		return (data->system = NULL, 1);
	}
	pthread_mutex_lock(&data->system->lock);
	if (extract_args(data->settings, argc, argv))
		return (1);
	if (make_philos(data))
		return (1);
	finish_settings(data->philos, data->settings, data->settings->n_philo);
	data->system->status = ALL_ALIVE;
	pthread_mutex_unlock(&data->system->lock);
	return (0);
}
