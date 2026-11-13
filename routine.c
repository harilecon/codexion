/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tsitoand <tsitoand@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/04 08:26:35 by tsitoand          #+#    #+#             */
/*   Updated: 2026/11/13 05:18:39 by tsitoand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <unistd.h>
#include "codexion.h"

void ft_sleep(t_input_config *config, t_data *data, int duration);


void take_dongle(t_args *argument, int id)
{
	unsigned long long time;
	clock_gettime(CLOCK_MONOTONIC, &argument->data->time_now);
	time = (unsigned long long)argument->data->time_now.tv_sec * 1000000000ULL + (unsigned long long)argument->data->time_now.tv_nsec;
	

	pthread_mutex_lock((&argument->dongle[id].lock));
	printf("%llu %d has taken a dongle\n", 0LLU, id);

	if (id < argument->config->number_of_coders - 1) 
		pthread_mutex_lock(&argument->dongle[id+1].lock);
	else
		pthread_mutex_lock(&argument->dongle[0].lock);

}

void release_dongle(t_args *argument, int id)
{

	pthread_mutex_unlock(&argument->dongle[id].lock);

	if (id < argument->config->number_of_coders - 1) 
		pthread_mutex_lock(&argument->dongle[id+1].lock);
	else
		pthread_mutex_unlock(&argument->dongle[0].lock);

}



void	compile(t_input_config *config, t_data *data)
{
	unsigned long long time_to_compile;

	clock_gettime(CLOCK_MONOTONIC, &data->time_now);
	time_to_compile = (unsigned long long)data->time_now.tv_sec * 1000000000ULL + (unsigned long long)data->time_now.tv_nsec;
	time_to_compile -= data->start_time;
	printf("%llu %u is compiling\n",time_to_compile/1000000ULL, data->id);
	
	usleep(config->time_to_compile * 1000);
	// ft_sleep(config, data, config->time_to_compile);
}


void	debug(t_input_config *config, t_data *data)
{
	unsigned long long time_to_debug;
	
	clock_gettime(CLOCK_MONOTONIC, &data->time_now);
	time_to_debug = (unsigned long long)data->time_now.tv_sec * 1000000000ULL + (unsigned long long)data->time_now.tv_nsec;
	time_to_debug -= data->start_time;
	
	printf("%llu %u is debugging\n",time_to_debug/1000000ULL, data->id);
	usleep(config->time_to_debug * 1000);
	// ft_sleep(config, data, config->time_to_debug);
}


void	refactor(t_input_config *config, t_data *data)
{
	unsigned long long time_to_refactor;
	
	clock_gettime(CLOCK_MONOTONIC, &data->time_now);
	time_to_refactor = (unsigned long long)data->time_now.tv_sec * 1000000000ULL + (unsigned long long)data->time_now.tv_nsec;
	time_to_refactor -= data->start_time;
	
	printf("%llu %u is refactoring\n",time_to_refactor/1000000ULL, data->id);
	usleep(config->time_to_refactor * 1000);
	// ft_sleep(config, data, config->time_to_refactor);
}


void ft_burnout(t_input_config *config, t_data *data)	
{
	unsigned long long time_to_burnout;
	
	clock_gettime(CLOCK_MONOTONIC, &data->time_now);
	time_to_burnout = (unsigned long long)data->time_now.tv_sec * 1000000000ULL + (unsigned long long)data->time_now.tv_nsec;
	
	time_to_burnout -= data->start_time;
	printf("%llu %d burned out\n", time_to_burnout/1000000ULL, data->id);
	config->all_is_ok = 0;
}


void	*ft_routine(void *args)
{
	t_args 	*argument = (t_args *)args;
	t_input_config *config;
	t_data *data;
	int	i;
	
	config = argument->config;
	data = argument->data;
	i = 0;
	
	while (i < config->number_of_compiles_required)
	{
		take_dongle(args, i);
		compile(config, data);
		if (!config->all_is_ok)
		{
			ft_burnout(config, data);
			return (NULL);
		}
		release_dongle(args, i);
		debug(config, data);
		if (!config->all_is_ok)
		{
			ft_burnout(config, data);
			return (NULL);
		}
		refactor(config, data);
		if (!config->all_is_ok)
		{
			ft_burnout(config, data);
			return (NULL);
		}
		i++;
	}
	return (NULL);
}


t_data	*initiat_data(t_data *data)
{
	struct timespec time_now;
	
	data->turn = 0;
	pthread_mutex_init(&data->key, NULL);
	clock_gettime(CLOCK_MONOTONIC, &time_now);
	
	data->start_time = (unsigned long long)time_now.tv_sec * 1000000000ULL + (unsigned long long)time_now.tv_nsec;
	
	
	return data;
}

void ft_sleep(t_input_config *config, t_data *data, int duration) //duration in millisecond
/*
1 millisecond = 1/1000 seconde
1 millisecond = 100 usecond
1 millisecond = 100_000 usecond
1 second = 1_000_000_000 nanosecond
*/
{
	unsigned long long	now_nanosecond;
	unsigned long long dif;
	unsigned long long test;
	unsigned long long time_goal;
	
	
	clock_gettime(CLOCK_MONOTONIC, &data->time_now);
	// 1_000_000_000_ULL
	now_nanosecond =duration*1000000000ULL + (unsigned long long)data->time_now.tv_sec * 1000000000ULL + (unsigned long long)data->time_now.tv_nsec;
	
	//              1000000000ULL
	test = duration*1000ULL; // => 200 milliscond => sleep 2_000_000 => 200_000_000 nanosecond

	// time_goal = now_nanosecond + duration*1000000000ULL;

	// while(test > 0)
	// {
	// 	usleep(200*1000); // sleep en microsecond 
	// 	clock_gettime(CLOCK_MONOTONIC, &data->time_now);
	// 	now_nanosecond = (unsigned long long)data->time_now.tv_sec * 1000000000ULL + (unsigned long long)data->time_now.tv_nsec;
		dif = time_goal - now_nanosecond;
		printf("%llu\n", now_nanosecond/1000);
		printf("%llu\n", test*1000);
		
	// }
	// printf("%llu", test);
	// usleep(test);
}