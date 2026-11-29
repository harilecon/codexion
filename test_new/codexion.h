/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tsitoand <tsitoand@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 08:25:21 by tsitoand          #+#    #+#             */
/*   Updated: 2026/11/29 10:14:41 by tsitoand         ###   ########.fr       */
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
	int		all_is_ok;
	char	*scheduler;
}				t_config;


typedef struct s_coderdata
{
	int					id;
	unsigned long long	start_time;
	int					compile_finished;
	t_config			*config;
}				t_coderdata;


typedef struct	s_data
{
	pthread_mutex_t		lock;
	pthread_cond_t		coder_cond;
	pthread_cond_t		sheduler_cond;
	t_coderdata			*coder;
	t_dongle			*dongle;
	t_config			*config;
	int					tmp_id;
	int					all_is_ok;
	unsigned long long	start_time;

}				t_data;


void *routine(void *arg);
t_config *validate_input(int argc, char **argv);
