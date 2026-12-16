/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gnadais- <gnadais-@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 18:57:20 by gnadais-          #+#    #+#             */
/*   Updated: 2026/12/16 18:57:20 by gnadais-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include "struct.h"
# include <stdlib.h>
# include <stdio.h>
# include <unistd.h>
# include <sys/time.h>
# include <string.h>

# define BYPASS_MARGIN 10
# define START_STAGGER 5

int			validator(int argc, char *argv[]);
t_data		create_data(char *argv[]);

t_heap		create_heap(t_compare cmp);
void		destroy_heap(t_heap *heap);
t_heap_node	*new_node(t_request r);
void		swap_node_requests(t_heap_node *a, t_heap_node *b);
int			get_mask(int index);
t_request	heap_peek(t_heap *heap);
int			heap_insert(t_heap *heap, t_request r);
t_request	heap_pop(t_heap *heap);
int			heap_remove(t_heap *heap, int coder_id);
t_compare	get_compare(t_schedule sch);
int			compare_fifo(t_request a, t_request b);
int			compare_edf(t_request a, t_request b);

t_dongle	*create_dongles(int n, t_schedule sch);
void		destroy_dongles(t_dongle *dongles, int n);
t_request	make_request(t_coder *coder);
int			add_request(t_dongle *dongle, t_request r);
int			is_first_in_heap(t_dongle *dongle, int coder_id);
int			acquire_dongles(t_coder *coder);
void		release_dongles(t_coder *coder);
void		lock_neighbourhood(t_coder *coder, t_lockset *set);
void		unlock_neighbourhood(t_lockset *set);
int			is_free(t_dongle *dongle, t_sim *sim);
int			may_use(t_dongle *dongle, t_coder *coder);

t_coder		*create_coders(t_dongle *dongles, int n, t_sim *sim);
void		destroy_coders(t_coder *coders, int n);
long		get_last_compiled(t_coder *coder);
void		set_last_compiled(t_coder *coder);
void		increment_compilation(t_coder *coder);
int			get_n_compilation(t_coder *coder);

t_sim		*create_simulation(char *argv[]);
void		destroy_simulation(t_sim *sim);
int			start_simulation(t_sim *sim);
void		stop_simulation(t_sim *sim);
void		announce_burnout(t_sim *sim, t_coder *coder);
int			sim_stopped(t_sim *sim);
void		print_message(t_sim *sim, t_coder *coder, char *message);

void		*coder_routine(void *arg);
void		*monitor_routine(void *arg);

long		get_time_ms(void);
long		timestamp(t_sim *sim);
void		smart_sleep(t_sim *sim, long duration);
void		cond_wait(pthread_cond_t *cond, pthread_mutex_t *mutex, long time);

int			compile(t_coder *coder);
int			debug(t_coder *coder);
int			refactor(t_coder *coder);

#endif
