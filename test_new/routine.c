/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tsitoand <tsitoand@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 08:25:44 by tsitoand          #+#    #+#             */
/*   Updated: 2026/11/29 13:24:10 by tsitoand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"


void ft_sleep(t_data *data, int duration)
{
	unsigned long long	now_nanosecond;
	unsigned long long	time_goal;
	unsigned long long	remaining;
	struct timespec			time_now;
	
	
	
	clock_gettime(CLOCK_MONOTONIC, &time_now);

	now_nanosecond =(unsigned long long)time_now.tv_sec * 1000000000ULL + (unsigned long long)time_now.tv_nsec;
	time_goal = now_nanosecond + duration*1000000;

	while (now_nanosecond < time_goal)
	{
		remaining = time_goal - now_nanosecond;
		if (remaining > 2000000ULL)
            usleep(1000);
        else if (remaining > 100000ULL)
            usleep(remaining / 1000ULL - 50);
        else
            usleep(1);
		if (data->all_is_ok == 0)
			return;

		clock_gettime(CLOCK_MONOTONIC, &time_now);
		now_nanosecond =(unsigned long long)time_now.tv_sec * 1000000000ULL + (unsigned long long)time_now.tv_nsec;
	}
}


void ft_compiling(t_data *data, int id)
{
	unsigned long long	now_nanosecond;
	struct timespec			time_now;

	// pthread_mutex_lock(&data->dongle[id].lock);
	// data->dongle[id].is_free = 0;
	// clock_gettime(CLOCK_MONOTONIC, &time);
	// now_nanosecond =(unsigned long long)time_now.tv_sec * 1000000000ULL + (unsigned long long)time_now.tv_nsec;
	// printf("%llu %d has taken a dongle", (now_nanosecond - data->start_time), id);
	

	// if (id != 1)
	// {
	// 	pthread_mutex_lock(&data->dongle[id - 1].lock);
	// 	data->dongle[id - 1].is_free = 0;
	// 	clock_gettime(CLOCK_MONOTONIC, &time);
	// 	now_nanosecond =(unsigned long long)time_now.tv_sec * 1000000000ULL + (unsigned long long)time_now.tv_nsec;
	// 	printf("%llu %d has taken a dongle", (now_nanosecond - data->start_time), id);
	// }
	// else
	// {
	// 	pthread_mutex_lock(&data->dongle[data->config->number_coders].lock);
	// 	data->dongle[data->config->number_coders].is_free = 0;
	// 	clock_gettime(CLOCK_MONOTONIC, &time);
	// 	now_nanosecond =(unsigned long long)time_now.tv_sec * 1000000000ULL + (unsigned long long)time_now.tv_nsec;
	// 	printf("%llu %d has taken a dongle", (now_nanosecond - data->start_time), id);
	
	// }

	clock_gettime(CLOCK_MONOTONIC, &time_now);
	now_nanosecond =(unsigned long long)time_now.tv_sec * 1000000000ULL + (unsigned long long)time_now.tv_nsec;

	printf("%llu %d is compiling\n", (now_nanosecond - data->start_time), id);
	ft_sleep(data, data->config->time_compile);

	// pthread_mutex_unlock(&data->dongle[id].lock);
	// data->dongle[id].is_free = 1;
	

	// if (id != 1)
	// {
	// 	pthread_mutex_unlock(&data->dongle[id - 1].lock);
	// 	data->dongle[id - 1].is_free = 1;
	// }
	// 	pthread_mutex_unlock(&data->dongle[data->config->number_coders].lock);
	// 	data->dongle[data->config->number_coders].is_free = 1;
}

void ft_debugging(t_data *data, int id)
{
	unsigned long long	now_nanosecond;
	struct timespec			time_now;

	clock_gettime(CLOCK_MONOTONIC, &time_now);
	now_nanosecond =(unsigned long long)time_now.tv_sec * 1000000000ULL + (unsigned long long)time_now.tv_nsec;
	
	printf("%llu %d is debugging\n", (now_nanosecond - data->start_time), id);
	ft_sleep(data, data->config->time_compile);
}

void ft_refactoring(t_data *data, int id)
{
	unsigned long long	now_nanosecond;
	struct timespec			time_now;

	clock_gettime(CLOCK_MONOTONIC, &time_now);
	now_nanosecond =(unsigned long long)time_now.tv_sec * 1000000000ULL + (unsigned long long)time_now.tv_nsec;
	
	printf("%llu %d is refactoring\n", (now_nanosecond - data->start_time), id);
	ft_sleep(data, data->config->time_compile);
}


void *routine(void *arg)
{
	int		id;
	t_coderdata	*data;

	data = (t_coderdata *)arg;

	// pthread_mutex_lock(&data->lock);
	// id = data->tmp_id;
	// pthread_mutex_unlock(&data->lock);

	printf("hello from %d  id = \n", data->id);

	// ft_compiling(data, id);
	// ft_debugging(data, id);
	// ft_refactoring(data, id);
	return (NULL);
}
