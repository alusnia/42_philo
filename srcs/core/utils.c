/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alusnia <alusnia@student.42Warsaw.pl>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/08 07:56:06 by alusnia           #+#    #+#             */
/*   Updated: 2026/06/24 11:02:02 by alusnia          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

void	set_status(t_system *system, t_status_enum new_status,
			t_status_change_enum type)
{
	if (type == STANDARD || type == LOCK_AND_CHANGE)
		pthread_mutex_lock(&system->lock);
	system->status = new_status;
	if (type == STANDARD || type == CHANGE_AND_RELEASE)
		pthread_mutex_unlock(&system->lock);
}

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
