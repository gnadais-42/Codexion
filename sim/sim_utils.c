/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sim_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gnadais- <gnadais-@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 18:57:20 by gnadais-          #+#    #+#             */
/*   Updated: 2026/12/16 18:57:20 by gnadais-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

int	sim_stopped(t_sim *sim)
{
	int	stopped;

	pthread_mutex_lock(&sim->stop_mutex);
	stopped = sim->stopped;
	pthread_mutex_unlock(&sim->stop_mutex);
	return (stopped);
}

static void	wake_all_dongles(t_sim *sim)
{
	int	i;

	i = 0;
	while (i < sim->data.n_coders)
	{
		pthread_mutex_lock(&sim->dongles[i].mutex);
		pthread_cond_broadcast(&sim->dongles[i].cond);
		pthread_mutex_unlock(&sim->dongles[i].mutex);
		i++;
	}
}

void	stop_simulation(t_sim *sim)
{
	pthread_mutex_lock(&sim->stop_mutex);
	sim->stopped = 1;
	pthread_mutex_unlock(&sim->stop_mutex);
	wake_all_dongles(sim);
}

/*
** The stop flag is set while the print mutex is held, so no other log line
** can be printed after the burnout line.
*/
void	announce_burnout(t_sim *sim, t_coder *coder)
{
	pthread_mutex_lock(&sim->print_mutex);
	pthread_mutex_lock(&sim->stop_mutex);
	sim->stopped = 1;
	pthread_mutex_unlock(&sim->stop_mutex);
	printf("%ld %d burned out\n", timestamp(sim), coder->id);
	pthread_mutex_unlock(&sim->print_mutex);
	wake_all_dongles(sim);
}

void	print_message(t_sim *sim, t_coder *coder, char *message)
{
	pthread_mutex_lock(&sim->print_mutex);
	if (!sim_stopped(sim))
		printf("%ld %d %s\n", timestamp(sim), coder->id, message);
	pthread_mutex_unlock(&sim->print_mutex);
}
