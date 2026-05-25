/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jpedra-v <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/12 15:46:01 by jpedra-v          #+#    #+#             */
/*   Updated: 2026/05/12 15:46:03 by jpedra-v         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	is_simulation_stopped(t_sim *sim)
{
	int	stop;

	pthread_mutex_lock(&sim->stop_mutex);
	stop = sim->stop;
	pthread_mutex_unlock(&sim->stop_mutex);
	return (stop);
}

static void	coder_think(t_coder *c)
{
	log_state(c->sim, c->id, "is debugging");
	usleep(c->sim->time_to_debug * 1000);
}

static void	coder_compile(t_coder *c)
{
	if (c->id == c->sim->n_coders)
	{
		take_dongle(c, c->right);
		take_dongle(c, c->left);
	}
	else
	{
		take_dongle(c, c->left);
		take_dongle(c, c->right);
	}

	log_state(c->sim, c->id, "is compiling");
	
	pthread_mutex_lock(&c->sim->stop_mutex);
	c->last_compile_start = timestamp_ms();
	pthread_mutex_unlock(&c->sim->stop_mutex);
	
	usleep(c->sim->time_to_compile * 1000);
	
	pthread_mutex_lock(&c->sim->stop_mutex);
	c->compile_count++;
	pthread_mutex_unlock(&c->sim->stop_mutex);
	
	if (c->id == c->sim->n_coders)
	{
		release_dongle(c, c->left, c->sim->dongle_cooldown);
		release_dongle(c, c->right, c->sim->dongle_cooldown);
	}
	else
	{
		release_dongle(c, c->right, c->sim->dongle_cooldown);
		release_dongle(c, c->left, c->sim->dongle_cooldown);
	}
}

void	*coder_routine(void *arg)
{
	t_coder	*c;

	c = (t_coder *)arg;
	while (!is_simulation_stopped(c->sim))
	{
		coder_compile(c);
		if (is_simulation_stopped(c->sim))
			break ;
				coder_think(c);
		if (is_simulation_stopped(c->sim))
			break ;
		log_state(c->sim, c->id, "is refactoring");
		usleep(c->sim->time_to_refactor * 1000);
	}
	return (NULL);
}
