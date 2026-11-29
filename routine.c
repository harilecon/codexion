/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tsitoand <tsitoand@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/04 08:26:35 by tsitoand          #+#    #+#             */
/*   Updated: 2026/11/28 11:20:13 by tsitoand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

// #include <stdio.h>
// #include <unistd.h>
// #include "codexion.h"

// void ft_sleep(t_input_config *config, t_data *data, int duration);


// void take_dongle(t_args *argument, int id)
// {
// 	unsigned long long time;
// 	int second;
// 	int first_lock;
// 	int second_lock;

// 	second = 0;
// 	if (argument->config->number_of_coders > 1)
// 		second = (id + 1) % argument->config->number_of_coders;
// 	first_lock = id;
// 	second_lock = second;
// 	if (second_lock < first_lock)
// 	{
// 		first_lock = second;
// 		second_lock = id;
// 	}
// 	pthread_mutex_lock(&argument->dongle[first_lock].lock);
// 	clock_gettime(CLOCK_MONOTONIC, &argument->data->time_now);
// 	time = (unsigned long long)argument->data->time_now.tv_sec * 1000000000ULL
// 		+ (unsigned long long)argument->data->time_now.tv_nsec;
// 	printf("%llu %d has taken a dongle\n",
// 		(time - argument->data->start_time) / 1000000, id);

// 	if (argument->config->number_of_coders > 1)
// 	{
// 		pthread_mutex_lock(&argument->dongle[second_lock].lock);
// 		clock_gettime(CLOCK_MONOTONIC, &argument->data->time_now);
// 		time = (unsigned long long)argument->data->time_now.tv_sec * 1000000000ULL
// 			+ (unsigned long long)argument->data->time_now.tv_nsec;
// 		printf("%llu %d has taken a dongle\n",
// 			(time - argument->data->start_time) / 1000000, id);
// 	}
// }

// void release_dongle(t_args *argument, int id)
// {
// 	int second;
// 	int first_lock;
// 	int second_lock;

// 	second = 0;
// 	if (argument->config->number_of_coders > 1)
// 		second = (id + 1) % argument->config->number_of_coders;
// 	first_lock = id;
// 	second_lock = second;
// 	if (second_lock < first_lock)
// 	{
// 		first_lock = second;
// 		second_lock = id;
// 	}
// 	pthread_mutex_unlock(&argument->dongle[second_lock].lock);
// 	if (argument->config->number_of_coders > 1)
// 		pthread_mutex_unlock(&argument->dongle[first_lock].lock);
// }


// void	compile(t_input_config *config, t_data *data)
// {
// 	unsigned long long time_to_compile;

// 	clock_gettime(CLOCK_MONOTONIC, &data->time_now);
// 	time_to_compile = (unsigned long long)data->time_now.tv_sec * 1000000000ULL + (unsigned long long)data->time_now.tv_nsec;
// 	time_to_compile -= data->start_time;
// 	printf("%llu %u is compiling\n",time_to_compile/1000000ULL, data->id);
// 	ft_sleep(config, data, config->time_to_compile);
// }


// void	debug(t_input_config *config, t_data *data)
// {
// 	unsigned long long time_to_debug;
	
// 	clock_gettime(CLOCK_MONOTONIC, &data->time_now);
// 	time_to_debug = (unsigned long long)data->time_now.tv_sec * 1000000000ULL + (unsigned long long)data->time_now.tv_nsec;
// 	time_to_debug -= data->start_time;
	
// 	printf("%llu %u is debugging\n",time_to_debug/1000000ULL, data->id);
// 	ft_sleep(config, data, config->time_to_debug);
// }


// void	refactor(t_input_config *config, t_data *data)
// {
// 	unsigned long long time_to_refactor;
	
// 	clock_gettime(CLOCK_MONOTONIC, &data->time_now);
// 	time_to_refactor = (unsigned long long)data->time_now.tv_sec * 1000000000ULL + (unsigned long long)data->time_now.tv_nsec;
// 	time_to_refactor -= data->start_time;
	
// 	printf("%llu %u is refactoring\n",time_to_refactor/1000000ULL, data->id);
// 	ft_sleep(config, data, config->time_to_refactor);
// }


// void ft_burnout(t_input_config *config, t_data *data)	
// {
// 	unsigned long long time_to_burnout;
	
// 	clock_gettime(CLOCK_MONOTONIC, &data->time_now);
// 	time_to_burnout = (unsigned long long)data->time_now.tv_sec * 1000000000ULL + (unsigned long long)data->time_now.tv_nsec;
	
// 	time_to_burnout -= data->start_time;
// 	printf("%llu %d burned out\n", time_to_burnout/1000000ULL, data->id);
// 	config->all_is_ok = 0;
// }


// void	*ft_routine(void *args)
// {
// 	t_args 	*argument = (t_args *)args;
// 	t_input_config *config;
// 	struct timespec	time_now;
// 	t_data *data;
// 	int		id;
// 	int	i;

// 	// clock_gettime(CLOCK_MONOTONIC, &time_now);
// 	// argument->head_node->start_count_nano = (unsigned long long)time_now.tv_sec * 1000000000ULL + (unsigned long long)time_now.tv_nsec;


// 	id = argument->id;

// 	i = 0;
	
// 	config = argument->config;
// 	data = argument->data;
// 	data->id = id;

// 	while (0) //(i < config->number_of_compiles_required)
// 	{
// 		take_dongle(args, id);
// 		compile(config, data);
// 		if (!config->all_is_ok)
// 		{
// 			ft_burnout(config, data);
// 			return (NULL);
// 		}
// 		release_dongle(args, id);

// 		// clock_gettime(CLOCK_MONOTONIC, &time_now);
// 		// argument->head_node->start_count_nano = (unsigned long long)time_now.tv_sec * 1000000000ULL + (unsigned long long)time_now.tv_nsec;

// 		debug(config, data);
// 		if (!config->all_is_ok)
// 		{
// 			ft_burnout(config, data);
// 			return (NULL);
// 		}
// 		refactor(config, data);
// 		if (!config->all_is_ok)
// 		{
// 			ft_burnout(config, data);
// 			return (NULL);
// 		}
// 		argument->head_node->cycle_count += 1;
// 		i++;
// 	}
// 	printf("%d\n", id);
// 	return (NULL);
// }


// t_data	*initiat_data(t_data *data)
// {
// 	struct timespec time_now;
	
// 	data->turn = 0;
// 	pthread_mutex_init(&data->key, NULL);
// 	clock_gettime(CLOCK_MONOTONIC, &time_now);
	
// 	data->start_time = (unsigned long long)time_now.tv_sec * 1000000000ULL + (unsigned long long)time_now.tv_nsec;
	
	
// 	return data;
// }

// void ft_sleep(t_input_config *config, t_data *data, int duration)
// {
// 	unsigned long long	now_nanosecond;
// 	unsigned long long	time_goal;
// 	unsigned long long	remaining;
	
	
// 	clock_gettime(CLOCK_MONOTONIC, &data->time_now);

// 	now_nanosecond =(unsigned long long)data->time_now.tv_sec * 1000000000ULL + (unsigned long long)data->time_now.tv_nsec;
// 	time_goal = now_nanosecond + duration*1000000;

// 	while (now_nanosecond < time_goal)
// 	{
// 		if (!config)
// 			break;
// 		remaining = time_goal - now_nanosecond;
// 		if (remaining > 2000000ULL)
//             usleep(1000);
//         else if (remaining > 100000ULL)
//             usleep(remaining / 1000ULL - 50);
//         else
//             usleep(1);
// 		clock_gettime(CLOCK_MONOTONIC, &data->time_now);
// 		now_nanosecond =(unsigned long long)data->time_now.tv_sec * 1000000000ULL + (unsigned long long)data->time_now.tv_nsec;
// 	}
// }


// void *sheduler_routine(void *args)
// {
// 	t_args *parameter;

// 	parameter = (t_args *)args;
// 	while (1)
// 	{
// 	if (!parameter->head_node)
// 		usleep(1000);

// 	if (!parameter->config->all_is_ok)
// 		break;
// 	}
// }

void *routine(void * args)
{
	
}