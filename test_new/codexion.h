/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tsitoand <tsitoand@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 08:25:21 by tsitoand          #+#    #+#             */
/*   Updated: 2026/11/30 23:43:41 by tsitoand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <pthread.h>

typedef struct	s_dongle
{
	int				dongle_id;
	int				is_free;
	pthread_mutex_t	lock;
}				t_dongle;


typedef struct	s_config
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


typedef struct	s_common
{
	pthread_cond_t		coder_cond;
	pthread_cond_t		sheduler_cond;
	int					all_is_ok;
	unsigned long long	start_time;
	t_dongle			*dongle;
	
}				t_common;


typedef struct s_coderdata
{
	int					id;
	int					compile_finished;
	t_config			*config;
	t_common			*common;
}				t_coderdata;

typedef struct	s_node
{
	struct s_node	*next;
	int				id;
}					t_node;


void *routine(void *arg);
t_config *validate_input(int argc, char **argv);
void move_nth_to_last(t_node **address, int n);
int is_in_list(t_node *head, int id);
void rotate_node(t_node **address);
void print_node(t_node *head);
t_node *append_node(t_node **address, t_node *new);
t_node *new_node(int id);
