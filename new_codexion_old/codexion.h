/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tsitoand <tsitoand@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 19:00:22 by tsitoand          #+#    #+#             */
/*   Updated: 2026/11/20 06:03:17 by tsitoand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>



typedef struct	s_config
{
	int					nb_coders;
	int					time_burnout;
	int					time_compile;
	int					time_debug;
	int					time_refactor;
	int					nb_compiles;
	int					dongle_cooldown;
	int					all_is_ok;
	char				*scheduler;
	unsigned long long	start_time;
}				t_config;

typedef struct	s_heap
{
	int	id;
	int	count_cycle;
}				t_heap;

typedef struct	s_data
{
	int	coder_id;
	int	is_alive;
}				t_data;


typedef struct	s_parameter
{
	t_data		*data;
	t_config	*config;
}				t_parameter;


typedef struct	s_dongle
{
	int				dongle_id;
	int				is_taken;
	int				next_dongle;
	pthread_mutex_t	lock;
}				t_dongle;



int ft_isdigit(char *s);
int int_validator(char* s);
int	ft_strcmp(char* s1, char* s2);
int ft_strlen(char* s);
void ft_sleep(int duration);
t_config *validate_input(int argc, char **argv);