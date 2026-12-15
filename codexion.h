/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tsitoand <tsitoand@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 08:25:21 by tsitoand          #+#    #+#             */
/*   Updated: 2026/12/15 07:58:41 by tsitoand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <stdio.h>
# include <unistd.h>
# include <stdlib.h>
# include <pthread.h>
# include <stdint.h>
# include <limits.h>

typedef struct s_dongle
{
	int					dongle_id;
	int					used;
	int					is_free;
	unsigned long long	release_time;
	int					queue[2];
	int					size;
	pthread_mutex_t		lock;
}				t_dongle;

typedef struct s_config
{
	int		number_coders;
	int		time_burnout;
	int		time_compile;
	int		time_debug;
	int		time_refactor;
	int		compiles_required;
	int		dongle_cooldown;
	char	*scheduler;
}				t_config;

typedef struct s_node
{
	struct s_node	*next;
	int				id;
}					t_node;

typedef struct s_common
{
	pthread_cond_t		coder_cond;
	pthread_cond_t		sheduler_cond;
	pthread_mutex_t		lock_queue;
	pthread_mutex_t		lock_print;
	int					all_is_ok;
	int					who_s_turn;
	unsigned long long	start_time;
	t_dongle			*dongle;
}				t_common;

typedef struct s_coderdata
{
	int					id;
	int					range;
	int					need_a;
	int					need_b;
	int					done;
	int					allowed;
	int					compile_finished;
	int					is_compiling;
	unsigned long long	start_compilation;
	t_config			*config;
	t_common			*common;
}				t_coderdata;

int					ft_strlen(char *s);
int					ft_isdigit(char *s);
int					ft_strcmp(char *s1, char *s2);
int					int_validator(char *s);
int					all_done(t_coderdata *data);
int					ft_is_ok(t_coderdata *data);
int					fill_config(t_config *config, char **argv);
int					skip(char *s);
int					can_grant(t_coderdata *data, int id);
t_coderdata			*set_value(t_coderdata *data, t_config *config);
t_config			*validate_input(int argc, char **argv);
t_node				*append_node(t_node **address, t_node *new);
t_node				*pop_n(t_node **address, int n);
void				destroy_common(t_common *common, int count);
unsigned long long	get_time(void);
void				ft_usleep(unsigned long long remaining);
void				ft_print(t_coderdata *data, char *msg);
void				ft_burnout(t_coderdata *data, int id);
void				ft_sleep(t_coderdata *data, int duration);
void				ft_compiling(t_coderdata *data);
void				ft_take_dongle(t_coderdata *data);
void				ft_release_dongle(t_coderdata *data);
void				ft_debugging(t_coderdata *data);
void				ft_refactoring(t_coderdata *data);
void				*routine(void *arg);
int					start_coders(t_coderdata *data, pthread_t *thread,
						int *created);
void				stop_threads(t_coderdata *data, pthread_t *thread,
						int created, pthread_t scheduler);
void				*sheduling(void *arg);
void				check_burnout(t_coderdata *data);
void				request_dongles(t_coderdata *coder);
#endif
