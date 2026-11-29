/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tsitoand <tsitoand@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/27 18:54:17 by tsitoand          #+#    #+#             */
/*   Updated: 2026/11/29 08:23:27 by tsitoand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <pthread.h>
#include <time.h>


typedef struct 
{
	int		number_of_coders;
	int		time_to_burnout;
	int		time_to_compile;
	int		time_to_debug;
	int		time_to_refactor;
	int		number_of_compiles_required;
	int		dongle_cooldown;
	int		all_is_ok;
	int		is_finish;
	char*	scheduler;
}    t_input_config;


typedef struct
{
	unsigned	int		id;
	unsigned long long	start_time;
	unsigned	int		turn;
	pthread_mutex_t		key;
	struct timespec		time_now;
}	t_data;


typedef struct s_dongle
{
	pthread_mutex_t		lock;
	int					id;
	int					is_taken;
	unsigned long long	time_to_clean;
}			t_dongle;


typedef struct s_heap
{
	unsigned long long	*start_count_nano;
	struct s_heap		*next;
	int					id;
	int					cycle_count;
}				t_heap;

typedef struct	s_filecoder
{
	int	id;
	int is_alive;
}				t_filecoder;


typedef struct s_args
{
		t_input_config	*config;
		t_data			*data;
		t_dongle		*dongle;
		int				id;
		
		t_heap			*head_node;
}				t_args;


t_data *initiat_data(t_data *data);
void *ft_routine(void *args);
int	ft_strcmp(char* s1, char* s2);
int ft_strlen(char* s);
int int_validator(char* s);
t_heap *create_node(int id);
void print_heap(t_heap *heap);
void free_heap(t_heap *heap);
void append_node(t_heap **node, t_heap *new);
void rotate(t_heap **heap);
t_heap *pop_front(t_heap **heap);
t_heap	*take_n_em_element(int n, t_heap **heap);
void *sheduler_routine(void *args);