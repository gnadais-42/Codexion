/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gnadais- <gnadais-@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 18:57:20 by gnadais-          #+#    #+#             */
/*   Updated: 2026/12/16 18:57:20 by gnadais-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

/*
** The same request (same deadline, time and id) goes into both dongles'
** heaps, so every waiting coder has one key that is strictly ordered
** against all others. The coder with the smallest key is first in both of
** its heaps, which is what rules out a circular wait.
*/
t_request	make_request(t_coder *coder)
{
	t_request	r;

	r.coder_id = coder->id;
	r.deadline = get_last_compiled(coder) + coder->sim->data.t_burnout;
	r.time_of_creation = get_time_ms();
	return (r);
}

int	add_request(t_dongle *dongle, t_request r)
{
	int	success;

	pthread_mutex_lock(&dongle->mutex);
	success = heap_insert(&dongle->heap, r);
	pthread_cond_broadcast(&dongle->cond);
	pthread_mutex_unlock(&dongle->mutex);
	return (success);
}

int	is_first_in_heap(t_dongle *dongle, int coder_id)
{
	return (heap_peek(&dongle->heap).coder_id == coder_id);
}
