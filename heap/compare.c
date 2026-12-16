/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   compare.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gnadais- <gnadais-@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 18:57:20 by gnadais-          #+#    #+#             */
/*   Updated: 2026/12/16 18:57:20 by gnadais-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

t_compare	get_compare(t_schedule sch)
{
	if (sch == FIFO)
		return (compare_fifo);
	else
		return (compare_edf);
}

/*
** Final tie-breaker, used when two requests are equal on every other key:
** odd-numbered coders first, then the lower number. Neighbours have
** different parity, so on a tie every other coder goes first instead of a
** chain 1 < 2 < 3 < ... where each coder waits for the previous one.
*/
static int	compare_ids(int a, int b)
{
	if (a % 2 != b % 2)
		return (a % 2 == 1);
	return (a < b);
}

int	compare_fifo(t_request a, t_request b)
{
	if (a.time_of_creation < b.time_of_creation)
		return (1);
	else if (a.time_of_creation > b.time_of_creation)
		return (0);
	return (compare_ids(a.coder_id, b.coder_id));
}

int	compare_edf(t_request a, t_request b)
{
	if (a.deadline < b.deadline)
		return (1);
	else if (a.deadline > b.deadline)
		return (0);
	return (compare_ids(a.coder_id, b.coder_id));
}
