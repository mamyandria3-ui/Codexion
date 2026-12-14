/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rivandri <rivandri@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 10:02:23 by rivandri          #+#    #+#             */
/*   Updated: 2026/12/13 17:54:00 by rivandri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <stdlib.h>
# include <stdio.h>
# include <string.h>
# include <pthread.h>
# include <sys/time.h>
# include <unistd.h>

# define CODEXION_FIFO 0
# define CODEXION_EDF 1
# define STATE_WAIT 0
# define STATE_COMPILE 1
# define STATE_DEBUG 2
# define STATE_REFACTOR 3
# define STATE_STOP 4

typedef struct s_coder	t_coder;
typedef struct s_shared	t_shared;

typedef struct s_request
{
	int		coder_id;
	int		arrival_seq;
	long	deadline;
}	t_request;

typedef struct s_heap
{
	t_request	*data;
	int			size;
	int			capacity;
}	t_heap;

struct s_coder
{
	int			id;
	pthread_t	thread;
	t_shared	*shared;
	int			compiles_done;
	long		last_compile_start;
	int			state;
};

typedef struct s_dongle
{
	pthread_mutex_t	mutex;
	pthread_cond_t	cond;
	int				available;
	long			cooldown_until;
	t_heap			queue;
	long			arrival_counter;
}	t_dongle;

struct s_shared
{
	int				n;
	int				time_to_burnout;
	int				time_to_compile;
	int				time_to_debug;
	int				time_to_refactor;
	int				compiles_required;
	int				dongle_cooldown;
	int				scheduler;
	long			start_ms;
	t_coder			*coders;
	t_dongle		*dongles;
	pthread_mutex_t	state_mutex;
	pthread_mutex_t	log_mutex;
	int				stop;
	pthread_t		monitor_thread;
};

int				ft_atoi_strict(const char *str, int *out);
int				parse_scheduler(const char *str);
int				parse_args(int ac, char **argv, t_shared *s);
int				heap_init(t_heap *h, int capacity);
void			heap_free(t_heap *h);
void			heap_push(t_shared *s, t_heap *h, t_request req);
t_request		heap_pop(t_shared *s, t_heap *h);
t_request		*heap_peek(t_heap *h);
int				heap_empty(t_heap *h);
int				take_dongle(t_shared *s, t_coder *c, int idx);
void			release_dongle(t_shared *s, int idx);
int				take_two_dongles(t_shared *s, t_coder *c);
int				init_shared(t_shared *s);
void			cleanup_shared(t_shared *s);
long			get_time_ms(void);
long			coder_deadline(t_shared *s, t_coder *c);
int				req_priority(t_shared *s, t_request *a, t_request *b);
int				is_stop(t_shared *s);
void			set_stop(t_shared *s);
struct timespec	ms_to_timespec(long ms);
long			compute_wait(t_dongle *d, int coder_id);
void			*coder_routine(void *arg);
void			sleep_ms(t_shared *s, long ms);
long			elapsed_ms(t_shared *s);
void			log_take(t_shared *s, int id);
void			log_compiling(t_shared *s, int id);
void			log_debugging(t_shared *s, int id);
void			log_refactoring(t_shared *s, int id);
void			log_burnout(t_shared *s, int id);
void			*monitor_routine(void *arg);
int				start_simulation(t_shared *s);
void			join_all(t_shared *s);

#endif
