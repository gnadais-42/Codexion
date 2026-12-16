/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   acquire_dongles.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gnadais- <gnadais-@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 18:57:20 by gnadais-          #+#    #+#             */
/*   Updated: 2026/12/16 18:57:20 by gnadais-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

/*
** Takes both dongles at once, or neither: a coder never holds one dongle
** while waiting for the other.
*/
static int	try_take_both(t_coder *coder)
{
	t_lockset	set;
	int			taken;

	lock_neighbourhood(coder, &set);
	taken = (is_free(coder->left, coder->sim)
			&& is_free(coder->right, coder->sim)
			&& may_use(coder->left, coder)
			&& may_use(coder->right, coder));
	if (taken)
	{
		heap_remove(&coder->left->heap, coder->id);
		heap_remove(&coder->right->heap, coder->id);
		coder->left->available = 0;
		coder->right->available = 0;
	}
	unlock_neighbourhood(&set);
	return (taken);
}

/*
** Between two tries the coder sleeps on a dongle's condition variable.
** Releases broadcast on it; the 1 ms timeout covers changes on the other
** dongles of the neighbourhood.
*/
static int	wait_for_both(t_coder *coder)
{
	while (!sim_stopped(coder->sim))
	{
		if (try_take_both(coder))
			return (1);
		pthread_mutex_lock(&coder->left->mutex);
		cond_wait(&coder->left->cond, &coder->left->mutex, 1);
		pthread_mutex_unlock(&coder->left->mutex);
	}
	return (0);
}

/*
** With a single coder there is a single dongle: the coder takes it and can
** never compile, so it waits until the monitor declares the burnout.
*/
static int	lonely_coder(t_coder *coder)
{
	print_message(coder->sim, coder, "has taken a dongle");
	while (!sim_stopped(coder->sim))
		usleep(500);
	return (0);
}

int	acquire_dongles(t_coder *coder)
{
	t_request	request;

	if (coder->left == coder->right)
		return (lonely_coder(coder));
	request = make_request(coder);
	if (!add_request(coder->left, request)
		|| !add_request(coder->right, request))
	{
		stop_simulation(coder->sim);
		return (0);
	}
	if (!wait_for_both(coder))
		return (0);
	print_message(coder->sim, coder, "has taken a dongle");
	print_message(coder->sim, coder, "has taken a dongle");
	return (1);
}
