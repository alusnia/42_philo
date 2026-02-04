/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alusnia <alusnia@student.42Warsaw.pl>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/03 15:03:16 by alusnia           #+#    #+#             */
/*   Updated: 2025/12/22 12:56:51 by alusnia          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

struct timeval	assign_start(unsigned int n_philo)
{
	struct timeval	ts;
	long long		val;

	gettimeofday(&ts, NULL);
	val = n_philo * 250;
	ts.tv_usec += val % 1000000 + 10000;
	// printf("%lu : %lu\n", ts.tv_sec, ts.tv_usec);
	if (ts.tv_usec >= 1000000)
	{
		ts.tv_sec++;
		ts.tv_usec = ts.tv_usec % 1000000;
	}
	ts.tv_sec += val / 1000000;
	return (ts);
}

void	kill_program(t_data *data)
{
	t_philo	*temp;

	if (data && data->philo_list)
	{
		temp = data->philo_list;
		if (data->philo_list->prev)
			data->philo_list->prev->next = NULL;
		while (temp)
		{
			temp = temp->next;
			if (data->philo_list)
			{
				pthread_mutex_destroy(&(data->philo_list->fork));
				pthread_mutex_destroy(&(data->philo_list->grab_fork));
				free (data->philo_list);
			}
			data->philo_list = temp;
		}
	}
	if (data)
		free(data);
}

void	philo_add_back(t_data **data, t_philo *philo)
{
	t_philo *temp;

	if (!(*data)->philo_list)
		(*data)->philo_list = philo;
	else
	{
		temp = (*data)->philo_list;
		while (temp->next)
			temp = temp->next;
		temp->next = philo;
		philo->prev = temp;
		if (philo->index == (*data)->n_philo)
		{
			philo->next = (*data)->philo_list;
			(*data)->philo_list->prev = philo;
		}
	}
}

t_philo	*init_philo(t_data *data, unsigned int i)
{
	t_philo	*philo;

	philo = malloc(sizeof(t_philo));
	if (!philo)
		return (NULL);
	if (pthread_mutex_init(&(philo->fork), NULL) || pthread_mutex_init(&(philo->grab_fork), NULL))
		return (NULL);
	philo->prev = NULL;
	philo->next = NULL;
	philo->index = i;
	philo->n_of_eat = 0;
	data = data;

	return (philo);
}

t_data	*init_data(t_data *data, int argc, char **argv)
{
	unsigned int	i;
	t_philo			*philo;
	struct timeval	end;

	data = malloc(sizeof(t_data));
	if (!data)
		exit(0);
	i = 0;
	if (!ft_atoui(argv[1], &(data->n_philo)) ||
		!ft_atoui(argv[2], &(data->ms_to_die)) ||
		!ft_atoui(argv[3], &(data->ms_to_eat)) ||
		!ft_atoui(argv[4], &(data->ms_to_sleep)))
		kill_program(data);
	if (argc == 6)
	{
		if (!ft_atoui(argv[5], &(data->n_of_eat)))
			kill_program(data);
	}
	data->philo_list = NULL;
	data->start = assign_start(data->n_philo);
	while (i++ < data->n_philo)
	{
		philo = init_philo(data, i);
		if (!philo)
			kill_program(data);
		philo_add_back(&data, philo);
	}
	gettimeofday(&end, NULL);
	printf("%lu : %lu\n", data->start.tv_sec, data->start.tv_usec);
	printf("%lu : %lu\n", end.tv_sec, end.tv_usec);
	return (data);
}

int	main(int argc, char **argv)
{
	t_data	*data;

	data = NULL;
	if (argc != 5 && argc != 6)
		return (0);
	data = init_data(data, argc, argv);
	kill_program(data);
	return (0);
}