/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tsitoand <tsitoand@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/04 08:26:35 by tsitoand          #+#    #+#             */
/*   Updated: 2026/11/04 15:40:33 by tsitoand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <unistd.h>
#include "codexion.h"

void ft_sleep(t_input_config *config, t_data *data, int duration);


void	compile(t_input_config *config, t_data *data)
{
	unsigned long long time_to_compile;

	clock_gettime(CLOCK_MONOTONIC, &data->time_now);
	time_to_compile = (unsigned long long)data->time_now.tv_sec * 1000000000ULL + (unsigned long long)data->time_now.tv_nsec;
	time_to_compile -= data->start_time;
	printf("%llu %u is compiling\n",time_to_compile/1000000ULL, data->id);
	
	// usleep(config->time_to_compile * 1000);
	ft_sleep(config, data, config->time_to_compile);
}


void	debug(t_input_config *config, t_data *data)
{
	unsigned long long time_to_debug;
	
	clock_gettime(CLOCK_MONOTONIC, &data->time_now);
	time_to_debug = (unsigned long long)data->time_now.tv_sec * 1000000000ULL + (unsigned long long)data->time_now.tv_nsec;
	time_to_debug -= data->start_time;
	
	printf("%llu %u is debugging\n",time_to_debug/1000000ULL, data->id);
	// usleep(config->time_to_debug * 1000);
	ft_sleep(config, data, config->time_to_debug);
}


void	refactor(t_input_config *config, t_data *data)
{
	unsigned long long time_to_refactor;
	
	clock_gettime(CLOCK_MONOTONIC, &data->time_now);
	time_to_refactor = (unsigned long long)data->time_now.tv_sec * 1000000000ULL + (unsigned long long)data->time_now.tv_nsec;
	time_to_refactor -= data->start_time;
	
	printf("%llu %u is refactoring\n",time_to_refactor/1000000ULL, data->id);
	// usleep(config->time_to_refactor * 1000);
	ft_sleep(config, data, config->time_to_refactor);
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


void	ft_routine(t_input_config *config, t_data *data)
{
	int	i;
	
	i = 0;
	
	while (i < config->number_of_compiles_required)
	{ 
		compile(config, data);
		if (!config->all_is_ok)
		{
			ft_burnout(config, data);
			return;
		}
		debug(config, data);
		if (!config->all_is_ok)
		{
			ft_burnout(config, data);
			return;
		}
		refactor(config, data);
		if (!config->all_is_ok)
		{
			ft_burnout(config, data);
			return;
		}
		i++;
	}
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

void ft_sleep(t_input_config *config, t_data *data, int duration)
{
	unsigned long long	now_nanosecond;
	unsigned long long dif;
	clock_gettime(CLOCK_MONOTONIC, &data->time_now);
	now_nanosecond =duration* 1000000000ULL + (unsigned long long)data->time_now.tv_sec * 1000000000ULL + (unsigned long long)data->time_now.tv_nsec;
	
	// printf("now: %llu\n", now_nanosecond);
	// printf("before: %llu\n", data->start_time);
	dif = (now_nanosecond - data->start_time);
	// printf("diference nano: %llu\n", dif);
	// printf("diference micro: %llu\n", dif/1000000000);
	// printf("%d\n\n\n\n", duration);
	// int i = 0;
	// while (i < 50)
	// {
	// printf("difference: %llu\n", dif);
	// printf("duration: %llu\n", duration *1000000000LL);
	
	// printf("other diff: %llu\n", dif - duration*1000000000LL);
	// printf("other diff: %llu\n", dif - duration*1000000000);
	while((duration*1000000000LL + data->start_time ) - now_nanosecond < 50)
	{
		usleep(50*1000);
		clock_gettime(CLOCK_MONOTONIC, &data->time_now);
		now_nanosecond = (unsigned long long)data->time_now.tv_sec * 1000000000ULL + (unsigned long long)data->time_now.tv_nsec;
		// i++;
	}
}