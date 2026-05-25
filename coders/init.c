/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jpedra-v <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/12 15:45:38 by jpedra-v          #+#    #+#             */
/*   Updated: 2026/05/14 15:04:06 by jpedra-v         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	assign_dongles(t_sim *sim)
{
	int	i;

	i = 0;
	while (i < sim->n_coders)
	{
		sim->coders[i].id = i + 1;
		sim->coders[i].last_compile_start = sim->start_time;
		sim->coders[i].compile_count = 0;
		sim->coders[i].left = &sim->dongles[i];
		sim->coders[i].right = &sim->dongles[(i + 1) % sim->n_coders];
		sim->coders[i].sim = sim;
		i++;
	}
}

int	init_sim(t_sim *sim, int argc, char **argv)
{
	if (parse_args(sim, argc, argv) != 0)
		return (-1);
	if (init_mutexes(sim) != 0)
		return (-1);
	if (init_arrays(sim) != 0)
		return (-1);
	sim->stop = 0;
	sim->start_time = timestamp_ms();
	assign_dongles(sim);
	return (0);
}
