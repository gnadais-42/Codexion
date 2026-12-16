/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sim.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gnadais- <gnadais-@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 18:57:20 by gnadais-          #+#    #+#             */
/*   Updated: 2026/12/16 18:57:20 by gnadais-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

t_sim	*create_simulation(char *argv[])
{
	t_sim	*sim;

	sim = malloc(sizeof(t_sim));
	if (!sim)
		return (NULL);
	memset(sim, 0, sizeof(t_sim));
	pthread_mutex_init(&sim->stop_mutex, NULL);
	pthread_mutex_init(&sim->print_mutex, NULL);
	sim->stopped = 1;
	sim->data = create_data(argv);
	sim->dongles = create_dongles(sim->data.n_coders, sim->data.schedule);
	if (sim->dongles)
		sim->coders = create_coders(sim->dongles, sim->data.n_coders, sim);
	if (!sim->dongles || !sim->coders)
	{
		destroy_simulation(sim);
		return (NULL);
	}
	return (sim);
}

void	destroy_simulation(t_sim *sim)
{
	int	i;

	i = 0;
	while (i < sim->thread_count)
	{
		pthread_join(sim->coders[i].thread, NULL);
		i++;
	}
	if (sim->monitor_created)
		pthread_join(sim->monitor, NULL);
	destroy_dongles(sim->dongles, sim->data.n_coders);
	destroy_coders(sim->coders, sim->data.n_coders);
	pthread_mutex_destroy(&sim->print_mutex);
	pthread_mutex_destroy(&sim->stop_mutex);
	free(sim);
}

/*
** Creates every thread while holding stop_mutex. Each thread starts by
** reading the stop flag, so none of them can begin before all are created
** and the start time is set: every coder starts the race at the same time.
*/
static int	create_threads(t_sim *sim)
{
	int	i;

	i = 0;
	while (i < sim->data.n_coders)
	{
		if (pthread_create(&sim->coders[i].thread, NULL,
				coder_routine, &sim->coders[i]) != 0)
			return (0);
		sim->thread_count++;
		i++;
	}
	if (pthread_create(&sim->monitor, NULL, monitor_routine, sim) != 0)
		return (0);
	sim->monitor_created = 1;
	return (1);
}

int	start_simulation(t_sim *sim)
{
	int	i;
	int	ok;

	pthread_mutex_lock(&sim->stop_mutex);
	ok = create_threads(sim);
	sim->start_time = get_time_ms();
	i = 0;
	while (i < sim->data.n_coders)
	{
		sim->coders[i].last_compiled = sim->start_time;
		i++;
	}
	sim->stopped = !ok;
	pthread_mutex_unlock(&sim->stop_mutex);
	return (ok);
}
