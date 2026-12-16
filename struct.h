/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   struct.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gnadais- <gnadais-@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 18:57:20 by gnadais-          #+#    #+#             */
/*   Updated: 2026/12/16 18:57:20 by gnadais-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef STRUCT_H
# define STRUCT_H

# include <pthread.h>

typedef enum e_schedule
{
	FIFO,
	EDF
}	t_schedule;

typedef struct s_request
{
	int		coder_id;
	long	deadline;
	long	time_of_creation;
}	t_request;

typedef int	(*t_compare)(t_request a, t_request b);

typedef struct s_heap_node
{
	t_request			request;
	struct s_heap_node	*left;
	struct s_heap_node	*right;
	struct s_heap_node	*parent;
}	t_heap_node;

typedef struct s_heap
{
	t_heap_node	*head;
	int			size;
	t_compare	compare;
}	t_heap;

typedef struct s_data
{
	int			n_coders;
	int			t_burnout;
	int			t_compile;
	int			t_debug;
	int			t_refactor;
	int			n_compiles;
	int			d_cooldown;
	t_schedule	schedule;
}	t_data;

typedef struct s_dongle
{
	pthread_mutex_t	mutex;
	pthread_cond_t	cond;
	int				available;
	long			last_used;
	t_heap			heap;
}	t_dongle;

typedef struct s_lockset
{
	t_dongle	*d[4];
	int			n;
}	t_lockset;

typedef struct s_coder
{
	int				id;
	t_dongle		*left;
	t_dongle		*right;
	pthread_mutex_t	mutex;
	pthread_t		thread;
	int				times_compiled;
	long			last_compiled;
	struct s_sim	*sim;
}	t_coder;

typedef struct s_sim
{
	t_coder			*coders;
	t_dongle		*dongles;
	t_data			data;
	pthread_mutex_t	print_mutex;
	pthread_mutex_t	stop_mutex;
	pthread_t		monitor;
	int				stopped;
	long			start_time;
	int				thread_count;
	int				monitor_created;
}	t_sim;

#endif
