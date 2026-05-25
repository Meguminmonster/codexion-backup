/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scheduler_edf.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jpedra-v <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/12 15:47:01 by jpedra-v          #+#    #+#             */
/*   Updated: 2026/05/12 15:47:03 by jpedra-v         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static long	get_deadline(t_coder *c)
{
	long	last_start;

	pthread_mutex_lock(&c->sim->stop_mutex);
	last_start = c->last_compile_start;
	pthread_mutex_unlock(&c->sim->stop_mutex);
	return (last_start + c->sim->time_to_burnout);
}

static void	swap_nodes(t_coder **a, t_coder **b)
{
	t_coder	*tmp;

	tmp = *a;
	*a = *b;
	*b = tmp;
}

void	edf_push(t_dongle *d, t_coder *c)
{
	int	i;
	int	parent;

	d->heap[d->heap_size] = c;
	i = d->heap_size;
	d->heap_size++;
	while (i > 0)
	{
		parent = (i - 1) / 2;
		if (get_deadline(d->heap[i]) < get_deadline(d->heap[parent]))
		{
			swap_nodes(&d->heap[i], &d->heap[parent]);
			i = parent;
		}
		else
			break ;
	}
}

t_coder	*edf_peek(t_dongle *d)
{
	if (d->heap_size == 0)
		return (NULL);
	return (d->heap[0]);
}

void	edf_pop(t_dongle *d)
{
	int	i;
	int	l;
	int	r;
	int	s;

	if (!d->heap_size)
		return ;
	d->heap[0] = d->heap[--d->heap_size];
	i = 0;
	while (1)
	{
		l = 2 * i + 1;
		r = 2 * i + 2;
		s = i;
		if (l < d->heap_size
			&& get_deadline(d->heap[l]) < get_deadline(d->heap[s]))
			s = l;
		if (r < d->heap_size
			&& get_deadline(d->heap[r]) < get_deadline(d->heap[s]))
			s = r;
		if (s == i)
			break ;
		swap_nodes(&d->heap[i], &d->heap[s]);
		i = s;
	}
}
