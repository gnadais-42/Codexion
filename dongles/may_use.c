/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   may_use.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gnadais- <gnadais-@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 18:57:20 by gnadais-          #+#    #+#             */
/*   Updated: 2026/12/16 18:57:20 by gnadais-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

/*
** A dongle is free when nobody holds it and its cooldown is over.
** Called with the dongle's mutex held.
*/
int	is_free(t_dongle *dongle, t_sim *sim)
{
	if (!dongle->available)
		return (0);
	if (dongle->last_used == 0)
		return (1);
	return (get_time_ms() - dongle->last_used >= sim->data.d_cooldown);
}

static t_dongle	*other_dongle(t_coder *coder, t_dongle *dongle)
{
	if (coder->left == dongle)
		return (coder->right);
	return (coder->left);
}

/*
** Each dongle is shared by two coders, so its heap holds at most two
** requests. The coder may use the dongle when its request is first.
** Otherwise the neighbour W is first. The coder may still go ahead only if
** W cannot start right now anyway (its other dongle is busy, cooling down
** or promised to someone else), and W can afford to wait for this compile
** and the cooldown without getting close to its burnout deadline.
** Called with the mutexes of the coder's neighbourhood held.
*/
int	may_use(t_dongle *dongle, t_coder *coder)
{
	t_request	head;
	t_coder		*w;
	t_dongle	*other;
	t_sim		*sim;
	long		slack;

	head = heap_peek(&dongle->heap);
	if (head.coder_id == coder->id)
		return (1);
	sim = coder->sim;
	w = &sim->coders[head.coder_id - 1];
	other = other_dongle(w, dongle);
	if (is_first_in_heap(other, w->id) && is_free(other, sim))
		return (0);
	slack = head.deadline - get_time_ms();
	return (slack > sim->data.t_compile + sim->data.d_cooldown
		+ BYPASS_MARGIN);
}
