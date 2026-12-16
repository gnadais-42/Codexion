/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   data.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gnadais- <gnadais-@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 18:57:20 by gnadais-          #+#    #+#             */
/*   Updated: 2026/12/16 18:57:20 by gnadais-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

static t_schedule	get_schedule(char *sch)
{
	if (strcmp(sch, "fifo") == 0)
		return (FIFO);
	return (EDF);
}

t_data	create_data(char *argv[])
{
	t_data	data;

	data.n_coders = atoi(argv[1]);
	data.t_burnout = atoi(argv[2]);
	data.t_compile = atoi(argv[3]);
	data.t_debug = atoi(argv[4]);
	data.t_refactor = atoi(argv[5]);
	data.n_compiles = atoi(argv[6]);
	data.d_cooldown = atoi(argv[7]);
	data.schedule = get_schedule(argv[8]);
	return (data);
}
