/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jpedra-v <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/12 15:45:29 by jpedra-v          #+#    #+#             */
/*   Updated: 2026/05/12 15:45:31 by jpedra-v         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	start_threads(t_sim *sim)
{
	int	i;

	sim->start_time = timestamp_ms();
	i = 0;
	while (i < sim->n_coders)
	{
		sim->coders[i].last_compile_start = sim->start_time;
		if (pthread_create(&sim->coders[i].thread, NULL,
				coder_routine, &sim->coders[i]) != 0)
			return (-1);
		usleep(2000);
		i++;
	}
	if (pthread_create(&sim->monitor_thread, NULL,
			monitor_routine, sim) != 0)
		return (-1);
	return (0);
}

static void	join_threads(t_sim *sim)
{
	int	i;

	i = 0;
	while (i < sim->n_coders)
	{
		pthread_join(sim->coders[i].thread, NULL);
		i++;
	}
	pthread_join(sim->monitor_thread, NULL);
}

static void	free_all(t_sim *sim)
{
	int		i;
	t_node	*tmp;

	i = 0;
	while (i < sim->n_coders)
	{
		pthread_mutex_destroy(&sim->dongles[i].mutex);
		pthread_cond_destroy(&sim->dongles[i].cond);
		free(sim->dongles[i].heap);
		while (sim->dongles[i].fifo_head)
		{
			tmp = sim->dongles[i].fifo_head;
			sim->dongles[i].fifo_head = sim->dongles[i].fifo_head->next;
			free(tmp);
		}
		i++;
	}
	pthread_mutex_destroy(&sim->log_mutex);
	pthread_mutex_destroy(&sim->stop_mutex);
	free(sim->coders);
	free(sim->dongles);
}

int	main(int argc, char **argv)
{
	t_sim	sim;

	if (init_sim(&sim, argc, argv) != 0)
		return (1);
	if (start_threads(&sim) != 0)
		return (1);
	join_threads(&sim);
	free_all(&sim);
	return (0);
}
