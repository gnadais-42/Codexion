/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lockset.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gnadais- <gnadais-@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 18:57:20 by gnadais-          #+#    #+#             */
/*   Updated: 2026/12/16 18:57:20 by gnadais-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

/*
** Adds a dongle to the set, once, keeping the set sorted by address.
*/
static void	add_dongle(t_lockset *set, t_dongle *dongle)
{
	int	i;

	i = 0;
	while (i < set->n && set->d[i] != dongle)
		i++;
	if (i < set->n)
		return ;
	i = set->n;
	set->n++;
	while (i > 0 && set->d[i - 1] > dongle)
	{
		set->d[i] = set->d[i - 1];
		i--;
	}
	set->d[i] = dongle;
}

/*
** Locks the coder's two dongles and the far dongle of each neighbour
** (up to 4 dongles), always in address order so two coders can never
** deadlock on these mutexes. They are held only for a quick check.
*/
void	lock_neighbourhood(t_coder *coder, t_lockset *set)
{
	t_coder	*coders;
	int		n;
	int		i;

	coders = coder->sim->coders;
	n = coder->sim->data.n_coders;
	set->n = 0;
	add_dongle(set, coder->left);
	add_dongle(set, coder->right);
	add_dongle(set, coders[(coder->id - 2 + n) % n].left);
	add_dongle(set, coders[coder->id % n].right);
	i = 0;
	while (i < set->n)
	{
		pthread_mutex_lock(&set->d[i]->mutex);
		i++;
	}
}

void	unlock_neighbourhood(t_lockset *set)
{
	while (set->n > 0)
	{
		set->n--;
		pthread_mutex_unlock(&set->d[set->n]->mutex);
	}
}
