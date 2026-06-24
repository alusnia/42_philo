/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alusnia <alusnia@student.42Warsaw.pl>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/13 15:30:50 by alusnia           #+#    #+#             */
/*   Updated: 2026/06/24 11:03:53 by alusnia          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

long long	export_time(void)
{
	struct timeval	ts;

	gettimeofday(&ts, NULL);
	return (ts.tv_sec * 1000000 + ts.tv_usec);
}

void	ft_usleep(unsigned long long sleep_time)
{
	long long		now;
	long long		end;
	long long		time_left;

	now = export_time();
	end = now + sleep_time;
	while (now < end)
	{
		time_left = end - now;
		if (time_left > 1000)
			usleep(time_left - 100);
		now = export_time();
	}
}
