/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder_routine.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gnadais- <gnadais-@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 18:57:20 by gnadais-          #+#    #+#             */
/*   Updated: 2026/12/16 18:57:20 by gnadais-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

/*
** Even-numbered coders ask for their dongles a few ms after the others.
** Neighbours have different parity, so on the first round every other
** coder compiles instead of whoever's thread happened to run first.
*/
static void	stagger_start(t_coder *coder)
{
	long	delay;

	if (coder->id % 2 != 0)
		return ;
	delay = START_STAGGER;
	if (coder->sim->data.t_compile < delay)
		delay = coder->sim->data.t_compile;
	smart_sleep(coder->sim, delay);
}

void	*coder_routine(void *arg)
{
	t_coder	*coder;
	t_sim	*sim;

	coder = (t_coder *)arg;
	sim = coder->sim;
	if (!sim_stopped(sim))
		stagger_start(coder);
	while (!sim_stopped(sim))
	{
		if (!compile(coder))
			break ;
		if (!debug(coder))
			break ;
		if (!refactor(coder))
			break ;
	}
	return (NULL);
}
