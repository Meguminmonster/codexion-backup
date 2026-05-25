/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jpedra-v <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/12 15:46:24 by jpedra-v          #+#    #+#             */
/*   Updated: 2026/05/12 15:46:26 by jpedra-v         ###   ########.fr       */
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

static int	is_available(t_dongle *d, t_coder *c)
{
	long	now;

	now = timestamp_ms();
	if (now < d->cooldown_until)
		return (0);
	if (d->is_busy)
		return (0);
	if (c->sim->scheduler_mode == 0)
	{
		if (fifo_peek(d) != c)
			return (0);
	}
	else
	{
		if (edf_peek(d) != c)
			return (0);
	}
	return (1);
}

void	take_dongle(t_coder *c, t_dongle *d)
{
	pthread_mutex_lock(&d->mutex);
	if (c->sim->scheduler_mode == 0)
		fifo_enqueue(d, c);
	else
		edf_push(d, c);

	while (!is_available(d, c))
	{
		if (is_simulation_stopped(c->sim))
		{
			pthread_mutex_unlock(&d->mutex);
			return ;
		}
		pthread_cond_wait(&d->cond, &d->mutex);
	}

	if (is_simulation_stopped(c->sim))
	{
		pthread_mutex_unlock(&d->mutex);
		return ;
	}

	d->is_busy = 1;
	if (c->sim->scheduler_mode == 0)
		fifo_dequeue(d);
	else
		edf_pop(d);
	pthread_mutex_unlock(&d->mutex);
}

void	release_dongle(t_coder *c, t_dongle *d, long cooldown)
{
	(void)c;
	pthread_mutex_lock(&d->mutex);
	d->cooldown_until = timestamp_ms() + cooldown;
	d->is_busy = 0;
	pthread_cond_broadcast(&d->cond);
	pthread_mutex_unlock(&d->mutex);
}
