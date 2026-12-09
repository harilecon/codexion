/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tsitoand <tsitoand@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 08:25:44 by tsitoand          #+#    #+#             */
/*   Updated: 2026/12/08 15:43:47 by tsitoand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void ft_burnout(t_coderdata *data, int id);


void ft_sleep(t_coderdata *data, int duration)
{

	unsigned long long	now_nanosecond;
	unsigned long long	time_goal;
	unsigned long long	remaining;
	unsigned long long	burnout;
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

			
		clock_gettime(CLOCK_MONOTONIC, &time_now);
		now_nanosecond =(unsigned long long)time_now.tv_sec * 1000000000ULL + (unsigned long long)time_now.tv_nsec;
		
		if (data->common->all_is_ok == 0)
			return;
		if (!data->is_compiling)
		{
			burnout = data->start_compilation + (unsigned long long)data->config->time_burnout * 1000000ULL;
			if (now_nanosecond > burnout)
				ft_burnout(data, data->id);
		}
	}
}


void ft_compiling(t_coderdata *data, int id)
{
	unsigned long long	now_nanosecond;
	struct timespec			time_now;

	data->is_compiling = 1;
	clock_gettime(CLOCK_MONOTONIC, &time_now);
	now_nanosecond =(unsigned long long)time_now.tv_sec * 1000000000ULL + (unsigned long long)time_now.tv_nsec;

	printf("%llu %d is compiling\n", (now_nanosecond - data->common->start_time)/1000000ULL, id);
	ft_sleep(data, data->config->time_compile);

	clock_gettime(CLOCK_MONOTONIC, &time_now);
	now_nanosecond =(unsigned long long)time_now.tv_sec * 1000000000ULL + (unsigned long long)time_now.tv_nsec;
	
	data->start_compilation = (unsigned long long)time_now.tv_sec * 1000000000ULL + (unsigned long long)time_now.tv_nsec;
	data->is_compiling = 1;
}



void ft_take_dongle(t_coderdata *data, int id)
{
	unsigned long long	now_nanosecond;
	struct timespec			time_now;


	clock_gettime(CLOCK_MONOTONIC, &time_now);
	now_nanosecond =(unsigned long long)time_now.tv_sec * 1000000000ULL + (unsigned long long)time_now.tv_nsec;
	
	pthread_mutex_lock(&data->common->dongle[data->need_a].lock);
	printf("%llu %d has taken a dongle\n", (now_nanosecond - data->common->start_time)/1000000ULL, id);

	pthread_mutex_lock(&data->common->dongle[data->need_b].lock);
	printf("%llu %d has taken a dongle\n", (now_nanosecond - data->common->start_time)/1000000ULL, id);
	data->common->who_s_turn = -1;

	pthread_cond_signal(&data->common->sheduler_cond);
}

void ft_release_dongle(t_coderdata *data, int id)
{
	struct timespec			time_now;

	clock_gettime(CLOCK_MONOTONIC, &time_now);
	data->start_compilation = (unsigned long long)time_now.tv_sec * 1000000000ULL + (unsigned long long)time_now.tv_nsec;
	
	data->common->dongle[data->need_a].release_time = data->start_compilation;
	data->common->dongle[data->need_b].release_time = data->start_compilation;
	
	data->common->dongle[data->need_a].used++;
	data->common->dongle[data->need_b].used++;

	pthread_mutex_unlock(&data->common->dongle[data->need_a].lock);
	data->common->dongle[data->need_a].is_free = 1;
	
	pthread_mutex_unlock(&data->common->dongle[data->need_b].lock);
	data->common->dongle[data->need_b].is_free = 1;

	// printf("\033[33mdone\033[0m\n");
}


void ft_debugging(t_coderdata *data, int id)
{
	unsigned long long	now_nanosecond;
	struct timespec			time_now;

	clock_gettime(CLOCK_MONOTONIC, &time_now);
	now_nanosecond =(unsigned long long)time_now.tv_sec * 1000000000ULL + (unsigned long long)time_now.tv_nsec;
	
	printf("%llu %d is debugging\n", (now_nanosecond - data->common->start_time)/1000000ULL, id);
	ft_sleep(data, data->config->time_debug);
}

void ft_refactoring(t_coderdata *data, int id)
{
	unsigned long long	now_nanosecond;
	struct timespec			time_now;

	clock_gettime(CLOCK_MONOTONIC, &time_now);
	now_nanosecond =(unsigned long long)time_now.tv_sec * 1000000000ULL + (unsigned long long)time_now.tv_nsec;
	
	printf("%llu %d is refactoring\n", (now_nanosecond - data->common->start_time)/1000000ULL, id);
	ft_sleep(data, data->config->time_refactor);
}

void ft_burnout(t_coderdata *data, int id)
{
	unsigned long long	now_nanosecond;
	struct timespec			time_now;

	clock_gettime(CLOCK_MONOTONIC, &time_now);
	now_nanosecond =(unsigned long long)time_now.tv_sec * 1000000000ULL + (unsigned long long)time_now.tv_nsec;
	
	printf("%llu %d  burned out\n", (now_nanosecond - data->common->start_time)/1000000ULL, id);
	data->common->all_is_ok = 0;
}



void *routine(void *arg)
{
    int         i;
	int			todo = 0;
    t_coderdata *data;
	struct timespec			time_now;

    data = (t_coderdata *)arg;
    i = 0;

    pthread_mutex_lock(&data->common->lock_queue);
	
	if (!is_in_list(data->common->queue, data->id))
		append_node(&data->common->queue, new_node(data->id));

	clock_gettime(CLOCK_MONOTONIC, &time_now);
	data->start_compilation = (unsigned long long)time_now.tv_sec * 1000000000ULL + (unsigned long long)time_now.tv_nsec;

    pthread_cond_signal(&data->common->sheduler_cond);
    pthread_mutex_unlock(&data->common->lock_queue);

    while (i < data->config->compiles_required)
    {

		pthread_mutex_lock(&data->common->lock_queue);	
		if (!is_in_list(data->common->queue, data->id))
			append_node(&data->common->queue, new_node(data->id));

		pthread_cond_signal(&data->common->sheduler_cond);
		pthread_mutex_unlock(&data->common->lock_queue);

		pthread_mutex_lock(&data->common->lock_queue);
		while (!data->allowed)
		{
			// printf("help me please T_T %d \n", data->id);
			pthread_cond_wait(&data->common->coder_cond,
                &data->common->lock_queue);
		}
		data->allowed = 0;


		
		ft_take_dongle(data, data->id);

		pthread_cond_signal(&data->common->sheduler_cond);
		pthread_mutex_unlock(&data->common->lock_queue);

		if (!data->common->all_is_ok)
		{
			return (NULL);
		}
		
		ft_compiling(data, data->id);
		pthread_cond_signal(&data->common->sheduler_cond);

		data->compile_finished++;
		
		
		if (!data->common->all_is_ok)
		{
			return (NULL);
		}
		data->is_compiling = 0;
		ft_release_dongle(data, data->id);
		if (!data->common->all_is_ok)
		{
			return (NULL);
		}

		todo++;

		if (todo == data->config->compiles_required - 1)
		data->done = 1;

		pthread_cond_signal(&data->common->sheduler_cond);


		ft_debugging(data, data->id);
		if (!data->common->all_is_ok)
		{
			return (NULL);
		}

		ft_refactoring(data, data->id);

		if (!data->common->all_is_ok)
		{
			return (NULL);
		}

        i++;
    }
	printf("\033[033mdone\033[0m\n");
    return (NULL);
}
