/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scheduler_fifo.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jpedra-v <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/12 15:46:49 by jpedra-v          #+#    #+#             */
/*   Updated: 2026/05/12 15:46:51 by jpedra-v         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	fifo_enqueue(t_dongle *d, t_coder *c)
{
	t_node	*new_node;

	new_node = malloc(sizeof(t_node));
	if (!new_node)
		return ;
	new_node->coder = c;
	new_node->next = NULL;
	if (!d->fifo_head)
	{
		d->fifo_head = new_node;
		d->fifo_tail = new_node;
	}
	else
	{
		d->fifo_tail->next = new_node;
		d->fifo_tail = new_node;
	}
}

t_coder	*fifo_peek(t_dongle *d)
{
	if (!d->fifo_head)
		return (NULL);
	return (d->fifo_head->coder);
}

void	fifo_dequeue(t_dongle *d)
{
	t_node	*tmp;

	if (!d->fifo_head)
		return ;
	tmp = d->fifo_head;
	d->fifo_head = d->fifo_head->next;
	if (!d->fifo_head)
		d->fifo_tail = NULL;
	free(tmp);
}
