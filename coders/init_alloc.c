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

int	init_mutexes(t_sim *sim)
{
	if (pthread_mutex_init(&sim->log_mutex, NULL) != 0)
		return (-1);
	if (pthread_mutex_init(&sim->stop_mutex, NULL) != 0)
		return (-1);
	return (0);
}

static int	init_single_dongle(t_dongle *dongle, int n_coders)
{
	if (pthread_mutex_init(&dongle->mutex, NULL) != 0)
		return (-1);
	if (pthread_cond_init(&dongle->cond, NULL) != 0)
		return (-1);
	dongle->heap = malloc(sizeof(t_coder *) * n_coders);
	if (!dongle->heap)
		return (-1);
	dongle->heap_size = 0;
	dongle->fifo_head = NULL;
	dongle->fifo_tail = NULL;
	dongle->cooldown_until = 0;
	dongle->is_busy = 0;
	return (0);
}

int	init_arrays(t_sim *sim)
{
	int	i;

	sim->coders = malloc(sizeof(t_coder) * sim->n_coders);
	if (!sim->coders)
		return (-1);
	sim->dongles = malloc(sizeof(t_dongle) * sim->n_coders);
	if (!sim->dongles)
	{
		free(sim->coders);
		return (-1);
	}
	i = 0;
	while (i < sim->n_coders)
	{
		if (init_single_dongle(&sim->dongles[i], sim->n_coders) != 0)
			return (-1);
		i++;
	}
	return (0);
}
