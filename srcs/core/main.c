/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alusnia <alusnia@student.42Warsaw.pl>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/03 15:03:16 by alusnia           #+#    #+#             */
/*   Updated: 2026/06/24 11:01:37 by alusnia          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

int	main(const int argc, char **argv)
{
	t_data		data;
	t_settings	settings;
	t_system	status;

	memset(&data, 0, sizeof(t_data));
	memset(&settings, 0, sizeof(t_settings));
	memset(&status, 0, sizeof(t_system));
	data.settings = &settings;
	data.system = &status;
	if (argc != 5 && argc != 6)
		return (1);
	if (init_data(&data, argc, argv))
	{
		pthread_mutex_unlock(&data.system->lock);
		clean(&data);
		return (1);
	}
	monitor(&data);
	clean(&data);
	return (0);
}
