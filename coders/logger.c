/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   logger.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jpedra-v <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/12 15:45:51 by jpedra-v          #+#    #+#             */
/*   Updated: 2026/05/12 15:45:54 by jpedra-v         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	log_state(t_sim *sim, int id, const char *msg)
{
	long	t;

	pthread_mutex_lock(&sim->log_mutex);
	pthread_mutex_lock(&sim->stop_mutex);
	if (!sim->stop || strcmp(msg, "burned out") == 0)
	{
		t = elapsed_ms(sim->start_time);
		printf("%ld %d %s\n", t, id, msg);
		fflush(stdout);
	}
	pthread_mutex_unlock(&sim->stop_mutex);
	pthread_mutex_unlock(&sim->log_mutex);
}
