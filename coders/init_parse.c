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

static int	parse_int(const char *s)
{
	int	i;
	int	n;

	i = 0;
	n = 0;
	while (s[i] >= '0' && s[i] <= '9')
	{
		n = n * 10 + (s[i] - '0');
		i++;
	}
	if (s[i] != '\0')
		return (-1);
	return (n);
}

int	parse_args(t_sim *sim, int argc, char **argv)
{
	if (argc != 9)
		return (-1);
	sim->n_coders = parse_int(argv[1]);
	sim->time_to_burnout = parse_int(argv[2]);
	sim->time_to_compile = parse_int(argv[3]);
	sim->time_to_debug = parse_int(argv[4]);
	sim->time_to_refactor = parse_int(argv[5]);
	sim->compiles_required = parse_int(argv[6]);
	sim->dongle_cooldown = parse_int(argv[7]);
	if (sim->n_coders <= 0 || sim->time_to_burnout <= 0
		|| sim->time_to_compile <= 0 || sim->time_to_debug <= 0
		|| sim->time_to_refactor <= 0 || sim->compiles_required <= 0
		|| sim->dongle_cooldown < 0)
		return (-1);
	if (strcmp(argv[8], "fifo") == 0)
		sim->scheduler_mode = 0;
	else if (strcmp(argv[8], "edf") == 0)
		sim->scheduler_mode = 1;
	else
		return (-1);
	return (0);
}
