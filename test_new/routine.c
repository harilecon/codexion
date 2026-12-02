/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tsitoand <tsitoand@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 08:25:44 by tsitoand          #+#    #+#             */
/*   Updated: 2026/12/02 19:25:19 by tsitoand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"


void ft_sleep(t_coderdata *data, int duration, int id)
{

	unsigned long long	now_nanosecond;
	unsigned long long	time_goal;
	unsigned long long	remaining;
	struct timespec			time_now;
	
	
	
	clock_gettime(CLOCK_MONOTONIC, &time_now);

	now_nanosecond =(unsigned long long)time_now.tv_sec * 1000000000ULL + (unsigned long long)time_now.tv_nsec;
	time_goal = now_nanosecond + duration*1000000ULL;

	while (now_nanosecond < time_goal)
	{
		remaining = time_goal - now_nanosecond;
		if (remaining > 2000000ULL)
            usleep(1000);
        else if (remaining > 100000ULL)
            usleep(remaining / 1000ULL - 50);
        else
            usleep(1);

		
		if (data->common->all_is_ok == 0)
		{
			return;
		}

		clock_gettime(CLOCK_MONOTONIC, &time_now);
		now_nanosecond =(unsigned long long)time_now.tv_sec * 1000000000ULL + (unsigned long long)time_now.tv_nsec;
	}
}


void ft_compiling(t_coderdata *data, int id)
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

	printf("%llu %d is compiling\n", (now_nanosecond - data->common->start_time)/1000000ULL, id);
	ft_sleep(data, data->config->time_compile, id);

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

void ft_debugging(t_coderdata *data, int id)
{
	unsigned long long	now_nanosecond;
	struct timespec			time_now;

	clock_gettime(CLOCK_MONOTONIC, &time_now);
	now_nanosecond =(unsigned long long)time_now.tv_sec * 1000000000ULL + (unsigned long long)time_now.tv_nsec;
	
	printf("%llu %d is debugging\n", (now_nanosecond - data->common->start_time)/1000000ULL, id);
	ft_sleep(data, data->config->time_debug, id);
}

void ft_refactoring(t_coderdata *data, int id)
{
	unsigned long long	now_nanosecond;
	struct timespec			time_now;

	clock_gettime(CLOCK_MONOTONIC, &time_now);
	now_nanosecond =(unsigned long long)time_now.tv_sec * 1000000000ULL + (unsigned long long)time_now.tv_nsec;
	
	printf("%llu %d is refactoring\n", (now_nanosecond - data->common->start_time)/1000000ULL, id);
	ft_sleep(data, data->config->time_refactor, id);
}


void *routine(void *arg)
{
    int         i;
	int			todo = 0;
    t_coderdata *data;

    data = (t_coderdata *)arg;
    i = 0;

    pthread_mutex_lock(&data->common->lock_queue);
    if (!is_in_list(data->common->queue, data->id))
        append_node(&data->common->queue, new_node(data->id));

    pthread_cond_signal(&data->common->sheduler_cond);
    pthread_mutex_unlock(&data->common->lock_queue);

    while (i < data->config->compiles_required)
    {
		pthread_mutex_lock(&data->common->lock_queue);
		
        while (data->common->who_s_turn != data->id)
		{
			pthread_cond_wait(&data->common->coder_cond,
                &data->common->lock_queue);
				
		}
        data->common->who_s_turn = -1;
		
        // Les dongles sont déjà réservés par le scheduler.
        // ft_compiling(data, data->id);
        // printf("liberation %d\n", data->id);
		// printf("%d\n", data->id);
		// printf("%d\n", (data->id + 1) % data->config->number_coders);
		// sleep(1);
		usleep(200);
		
        // Le codeur libère les dongles après compilation.
        // ft_unlock_dongle(data);
		
        // pthread_mutex_lock(&data->common->lock_queue);
        data->common->dongle[data->need_a].is_free = 1;
        data->common->dongle[data->need_b].is_free = 1;
		data->compile_finished++;
		
		todo++;
		if (todo == data->config->compiles_required - 1)
		data->done = 1;
		
		
		pthread_cond_signal(&data->common->sheduler_cond);
        // pthread_mutex_unlock(&data->common->lock_queue);
		
		
		
        // ft_debugging(data, data->id);
        // ft_refactoring(data, data->id);
		
		// data[data->id].compile_finished++;
		pthread_mutex_unlock(&data->common->lock_queue);
        i++;
		printf("finish %d routine\n\n", data->id);
		// printf("\033[031mmaty ato\033[0m\n");
		if (i == data->config->compiles_required - 1)
			break;
    }
	printf("\033[033mall ops are done\n\033[0m\n");
    return (NULL);
}
