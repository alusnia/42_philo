/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alusnia <alusnia@student.42Warsaw.pl>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/08 07:56:06 by alusnia           #+#    #+#             */
/*   Updated: 2025/12/22 09:42:55 by alusnia          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	ft_isspace(int c)
{
	if ((c >= 9 && c <= 13) || c == 32)
		return (8192);
	return (0);
}

static int	ft_isdigit(int c)
{
	if (c >= '0' && c <= '9')
		return (2048);
	return (0);
}

int	ft_atoui(const char *nptr, unsigned int *x)
{
	unsigned int	temp;
	size_t			i;

	*x = 0;
	i = 0;
	while (nptr[i])
	{
		if ((ft_isspace(nptr[i]) || nptr[i] == '+')
			&& (i == 0 || ft_isspace(nptr[i - 1])))
			i++;
		else if (ft_isdigit(nptr[i]) != 0)
		{
			temp = (*x * 10) + (nptr[i++] - '0');
			if (temp / 10 != *x)
				return (*x = 0, 0);
			*x = temp;
		}
		else
			return (*x = 0, 0);
	}
	return (1);
}

// int	ft_usleep_philo(__useconds_t sec, t_data *data, t_philo *philo)
// {
// 	struct timeval	start;
// 	struct timeval	end;
// 	unsigned int	temp;

// 	gettimeofday(&start, NULL);
// 	while (1)
// 	{
// 		gettimeofday(&end, NULL);
// 		temp = end.tv_usec;
// 		if (temp <= philo->ts_eat)
// 			temp += 1000000;
// 		if (temp - philo->ts_eat >= data->ms_to_die)
// 			p_die();
// 		temp -= start.tv_usec;
// 		if (temp >= sec)
// 			break ;
// 	}
// 	return (0);
// }