/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gnadais- <gnadais-@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 18:57:20 by gnadais-          #+#    #+#             */
/*   Updated: 2026/12/16 18:57:20 by gnadais-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

void	swap_node_requests(t_heap_node *a, t_heap_node *b)
{
	t_request	tmp;

	tmp = a->request;
	a->request = b->request;
	b->request = tmp;
}

/*
** Returns the highest set bit of index, shifted right by one: the first
** bit of the path from the root to the node at that index.
*/
int	get_mask(int index)
{
	int	mask;

	mask = 1;
	while (mask <= index)
		mask <<= 1;
	return (mask >> 2);
}
