/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tsitoand <tsitoand@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 08:25:21 by tsitoand          #+#    #+#             */
/*   Updated: 2026/12/09 03:11:13 by tsitoand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <stdio.h>
# include <unistd.h>
# include <stdlib.h>
# include <pthread.h>
# include <time.h>

typedef struct s_dongle
{
	int					dongle_id;
	int					used;
	int					is_free;
	unsigned long long	release_time;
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
	t_node				*queue;
}				t_common;

typedef struct s_coderdata
{
	int					id;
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

/* utils.c */
int					ft_strlen(char *s);
int					ft_isdigit(char *s);
int					ft_strcmp(char *s1, char *s2);
unsigned long long	get_time(void);
void				ft_usleep(unsigned long long remaining);

/* parsing.c */
int					int_validator(char *s);
t_config			*validate_input(int argc, char **argv);

/* utils2.c / utils3.c : liste chainee */
t_node				*new_node(int id);
t_node				*append_node(t_node **address, t_node *new);
int					is_in_list(t_node *head, int id);
t_node				*pop_n(t_node **address, int n);
void				free_node(t_node **address);
int					len_node(t_node *node);
void				print_node(t_node *head);
void				rotate_node(t_node **address);
void				move_nth_to_last(t_node **address, int n);

/* init.c */
t_coderdata			*set_value(t_coderdata *data, t_config *config);

/* state.c */
int					ft_is_ok(t_coderdata *data);
void				ft_print(t_coderdata *data, int id, char *msg);
void				ft_burnout(t_coderdata *data, int id);
void				ft_wake_all(t_coderdata *data);
void				ft_sleep(t_coderdata *data, int duration);

/* actions.c */
void				ft_compiling(t_coderdata *data, int id);
void				ft_take_dongle(t_coderdata *data, int id);
void				ft_release_dongle(t_coderdata *data, int id);
void				ft_debugging(t_coderdata *data, int id);
void				ft_refactoring(t_coderdata *data, int id);

/* routine.c / sheduler.c / monitor.c */
void				*routine(void *arg);
void				*sheduling(void *arg);
void				check_burnout(t_coderdata *data);
int					all_done(t_coderdata *data);

#endif
