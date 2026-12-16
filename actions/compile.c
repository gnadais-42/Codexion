/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   compile.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gnadais- <gnadais-@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 18:57:20 by gnadais-          #+#    #+#             */
/*   Updated: 2026/12/16 18:57:20 by gnadais-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

int	compile(t_coder *coder)
{
	if (acquire_dongles(coder) == 0)
		return (0);
	if (sim_stopped(coder->sim))
	{
		release_dongles(coder);
		return (0);
	}
	set_last_compiled(coder);
	print_message(coder->sim, coder, "is compiling");
	smart_sleep(coder->sim, coder->sim->data.t_compile);
	release_dongles(coder);
	increment_compilation(coder);
	return (1);
}
