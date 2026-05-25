/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jpedra-v <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/12 15:46:14 by jpedra-v          #+#    #+#             */
/*   Updated: 2026/05/12 15:46:16 by jpedra-v         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	set_stop(t_sim *sim)
{
	pthread_mutex_lock(&sim->stop_mutex);
	sim->stop = 1;
	pthread_mutex_unlock(&sim->stop_mutex);
}

static int	check_burnout(t_sim *sim, t_coder *c)
{
	long	now;
	long	diff;

	now = timestamp_ms();
	pthread_mutex_lock(&sim->stop_mutex);
	diff = now - c->last_compile_start;
	pthread_mutex_unlock(&sim->stop_mutex);
	if (diff > sim->time_to_burnout)
	{
		log_state(sim, c->id, "burned out");
		fflush(stdout);
		set_stop(sim);
		usleep(2000);
		return (1);
	}
	return (0);
}

static int	is_stopped(t_sim *sim)
{
	int	stop;

	pthread_mutex_lock(&sim->stop_mutex);
	stop = sim->stop;
	pthread_mutex_unlock(&sim->stop_mutex);
	return (stop);
}

static int	all_finished(t_sim *sim)
{
	int	i;
	int	count;

	i = 0;
	while (i < sim->n_coders)
	{
		pthread_mutex_lock(&sim->stop_mutex);
		count = sim->coders[i].compile_count;
		pthread_mutex_unlock(&sim->stop_mutex);
		if (count < sim->compiles_required)
			return (0);
		i++;
	}
	return (1);
}

void	*monitor_routine(void *arg)
{
	t_sim	*sim;
	int		i;

	sim = (t_sim *)arg;
	while (!is_stopped(sim))
	{
		i = 0;
		while (i < sim->n_coders && !is_stopped(sim))
		{
			if (check_burnout(sim, &sim->coders[i]))
				return (NULL);
			i++;
		}
		if (!is_stopped(sim) && all_finished(sim))
		{
			set_stop(sim);
			return (NULL);
		}
		usleep(1000);
	}
	return (NULL);
}
