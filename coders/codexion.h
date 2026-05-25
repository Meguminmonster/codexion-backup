/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jpedra-v <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/12 15:46:01 by jpedra-v          #+#    #+#             */
/*   Updated: 2026/05/12 15:46:03 by jpedra-v         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <pthread.h>
# include <sys/time.h>
# include <stdlib.h>
# include <unistd.h>
# include <stdio.h>
# include <string.h>

typedef struct s_sim	t_sim;
typedef struct s_coder	t_coder;

typedef struct s_node
{
	t_coder			*coder;
	struct s_node	*next;
}	t_node;

typedef struct s_dongle
{
	pthread_mutex_t	mutex;
	pthread_cond_t	cond;
	long			cooldown_until;
	t_node			*fifo_head;
	t_node			*fifo_tail;
	t_coder			**heap;
	int				heap_size;
	int				is_busy;
}	t_dongle;

typedef struct s_coder
{
	int				id;
	long			last_compile_start;
	int				compile_count;
	t_dongle		*left;
	t_dongle		*right;
	t_sim			*sim;
	pthread_t		thread;
}	t_coder;

typedef struct s_sim
{
	int				n_coders;
	long			time_to_burnout;
	long			time_to_compile;
	long			time_to_debug;
	long			time_to_refactor;
	int				compiles_required;
	long			dongle_cooldown;
	int				scheduler_mode;

	long			start_time;
	int				stop;

	pthread_mutex_t	log_mutex;
	pthread_mutex_t	stop_mutex;

	t_coder			*coders;
	t_dongle		*dongles;

	pthread_t		monitor_thread;
}	t_sim;

/* init */
int		init_sim(t_sim *sim, int argc, char **argv);
int		init_mutexes(t_sim *sim);
int		init_arrays(t_sim *sim);
int		parse_args(t_sim *sim, int argc, char **argv);

/* dongle actions */
void	take_dongle(t_coder *c, t_dongle *d);
void	release_dongle(t_coder *c, t_dongle *d, long cooldown);

/* scheduler fifo */
void	fifo_enqueue(t_dongle *d, t_coder *c);
t_coder	*fifo_peek(t_dongle *d);
void	fifo_dequeue(t_dongle *d);

/* scheduler edf */
void	edf_push(t_dongle *d, t_coder *c);
t_coder	*edf_peek(t_dongle *d);
void	edf_pop(t_dongle *d);

/* logger */
void	log_state(t_sim *sim, int id, const char *msg);

/* coder thread */
void	*coder_routine(void *arg);

/* monitor */
void	*monitor_routine(void *arg);

/* utils */
long	timestamp_ms(void);
long	elapsed_ms(long start);

#endif
