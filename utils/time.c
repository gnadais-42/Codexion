/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gnadais- <gnadais-@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 18:57:20 by gnadais-          #+#    #+#             */
/*   Updated: 2026/12/16 18:57:20 by gnadais-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

long	get_time_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000L + tv.tv_usec / 1000L);
}

long	timestamp(t_sim *sim)
{
	return (get_time_ms() - sim->start_time);
}

/*
** Sleeps in short steps so the thread notices the end of the simulation.
*/
void	smart_sleep(t_sim *sim, long duration)
{
	long	start_time;

	start_time = get_time_ms();
	while (!sim_stopped(sim))
	{
		if (get_time_ms() - start_time >= duration)
			return ;
		usleep(300);
	}
}

void	cond_wait(pthread_cond_t *cond, pthread_mutex_t *mutex, long time)
{
	struct timeval	tv;
	struct timespec	ts;
	long			usec;

	gettimeofday(&tv, NULL);
	usec = tv.tv_usec + time * 1000L;
	ts.tv_sec = tv.tv_sec + usec / 1000000L;
	ts.tv_nsec = (usec % 1000000L) * 1000L;
	pthread_cond_timedwait(cond, mutex, &ts);
}
