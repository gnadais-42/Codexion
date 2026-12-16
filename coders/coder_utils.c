/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gnadais- <gnadais-@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 18:57:20 by gnadais-          #+#    #+#             */
/*   Updated: 2026/12/16 18:57:20 by gnadais-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

long	get_last_compiled(t_coder *coder)
{
	long	last;

	pthread_mutex_lock(&coder->mutex);
	last = coder->last_compiled;
	pthread_mutex_unlock(&coder->mutex);
	return (last);
}

void	set_last_compiled(t_coder *coder)
{
	pthread_mutex_lock(&coder->mutex);
	coder->last_compiled = get_time_ms();
	pthread_mutex_unlock(&coder->mutex);
}

void	increment_compilation(t_coder *coder)
{
	pthread_mutex_lock(&coder->mutex);
	coder->times_compiled++;
	pthread_mutex_unlock(&coder->mutex);
}

int	get_n_compilation(t_coder *coder)
{
	int	n;

	pthread_mutex_lock(&coder->mutex);
	n = coder->times_compiled;
	pthread_mutex_unlock(&coder->mutex);
	return (n);
}
