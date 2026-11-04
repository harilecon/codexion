/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tsitoand <tsitoand@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/27 18:54:17 by tsitoand          #+#    #+#             */
/*   Updated: 2026/11/04 10:16:29 by tsitoand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <pthread.h>

int	ft_strcmp(char* s1, char* s2);
int ft_strlen(char* s);
int int_validator(char* s);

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

void ft_routine(t_input_config *config, t_data *data);
t_data *initiat_data(t_data *data);