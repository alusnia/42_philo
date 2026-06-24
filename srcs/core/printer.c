/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   printer.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alusnia <alusnia@student.42Warsaw.pl>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/13 21:46:57 by alusnia           #+#    #+#             */
/*   Updated: 2026/06/24 11:48:08 by alusnia          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

static void	print_log(const long ts, const unsigned int index,
				const t_status_enum status)
{
	if (status == FORK)
		printf("%lu %u has taken a fork\n", ts, index);
	else if (status == EATING)
		printf("%lu %u is eating\n", ts, index);
	else if (status == SLEEPING)
		printf("%lu %u is sleeping\n", ts, index);
	else if (status == THINKING)
		printf("%lu %u is thinking\n", ts, index);
	else
		printf("%lu %u died\n", ts, index);
}

static long	get_relative_time(long long start_time)
{
	return ((export_time() - start_time) / 1000);
}

int	export_log(const unsigned int index, t_system *system,
				const t_status_enum status, long long start_time)
{
	int	ret;

	ret = 0;
	pthread_mutex_lock(&system->log_mutex);
	pthread_mutex_lock(&system->lock);
	if (system->status == ALL_ALIVE)
		print_log(get_relative_time(start_time), index, status);
	else
		ret = 1;
	pthread_mutex_unlock(&system->lock);
	pthread_mutex_unlock(&system->log_mutex);
	return (ret);
}

void	commit_death(const unsigned int index, t_system *system,
						long long start_time)
{
	set_status(system, STARVATION, LOCK_AND_CHANGE);
	print_log(get_relative_time(start_time), index, STARVATION);
	pthread_mutex_unlock(&system->lock);
}
