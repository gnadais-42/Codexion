/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor_routine.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gnadais- <gnadais-@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 18:57:20 by gnadais-          #+#    #+#             */
/*   Updated: 2026/12/16 18:57:20 by gnadais-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

static int	compiled_enough(t_coder *coder, int times_to_compile)
{
	return (get_n_compilation(coder) >= times_to_compile);
}

static int	burnout(t_coder *coder, long time_to_burnout)
{
	return (get_time_ms() - get_last_compiled(coder) >= time_to_burnout);
}

/*
** Returns the number of a coder who burned out, -1 when every coder has
** compiled enough, or 0 when the simulation goes on.
*/
static int	loop_through_coders(t_coder *coders, t_sim *sim)
{
	int	i;
	int	finished;

	i = 0;
	finished = 1;
	while (i < sim->data.n_coders)
	{
		if (burnout(&coders[i], (long)sim->data.t_burnout))
			return (i + 1);
		if (!compiled_enough(&coders[i], sim->data.n_compiles))
			finished = 0;
		i++;
	}
	if (finished)
		return (-1);
	return (0);
}

void	*monitor_routine(void *arg)
{
	t_sim	*sim;
	int		state;

	sim = (t_sim *)arg;
	while (!sim_stopped(sim))
	{
		state = loop_through_coders(sim->coders, sim);
		if (state == -1)
		{
			stop_simulation(sim);
			break ;
		}
		else if (state > 0)
		{
			announce_burnout(sim, &sim->coders[state - 1]);
			break ;
		}
		usleep(500);
	}
	return (NULL);
}
