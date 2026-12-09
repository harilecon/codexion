/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sheduler.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tsitoand <tsitoand@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 23:45:27 by tsitoand          #+#    #+#             */
/*   Updated: 2026/12/08 15:58:42 by tsitoand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"


static int dongle_ready(t_coderdata *data, int id)
{
	struct timespec			time_now;
	unsigned long long	now;

	clock_gettime(CLOCK_MONOTONIC, &time_now);
	now = (unsigned long long)time_now.tv_sec * 1000000000ULL + (unsigned long long)time_now.tv_nsec;

	return (data->common->dongle[id].is_free
		&& now >= data->common->dongle[id].release_time
			+ (unsigned long long)data->config->dongle_cooldown * 1000000ULL);
}


void *sheduling(void *arg)
{
    int k = 0;
    int finish = 0;
    t_coderdata *data;
    t_node      *current;
    int         i;
    
    i = 0;
    data = (t_coderdata *)arg;

    
    pthread_mutex_lock(&data->common->lock_queue);

    while (len_node(data->common->queue) < data->config->number_coders)
    {
        pthread_cond_wait(&data->common->sheduler_cond, &data->common->lock_queue);
    }
    print_node(data->common->queue);
    // printf("we got a probleme %d %d\n", len_node(data->common->queue), data->config->number_coders);
    // print_node(data->common->queue);
    
    while (data->common->all_is_ok)
    {
        current = data->common->queue;
        
        if(!current)
        {
            while (len_node(data->common->queue) < data->config->number_coders)
            {
                printf("\033[030mi'm tired\n\033[0m");
                pthread_cond_wait(&data->common->sheduler_cond, &data->common->lock_queue);
            }
            print_node(data->common->queue);
        }
        printf("\033[032mdead_lock\n\033[0m");
        
        i = 0;
        while (current)
        {
			if (
				dongle_ready(data, data[current->id].need_a)
				&&
				dongle_ready(data, data[current->id].need_b)
			)

            {
                data->common->who_s_turn = current->id;
                data[current->id].allowed = 1;
                
				pthread_mutex_lock(&data->common->dongle[data[current->id].need_a].lock);
				data->common->dongle[data[current->id].need_a].is_free = 0;
				pthread_mutex_unlock(&data->common->dongle[data[current->id].need_a].lock);
                
                
				pthread_mutex_lock(&data->common->dongle[data[current->id].need_b].lock);
				data->common->dongle[data[current->id].need_b].is_free = 0;
				pthread_mutex_unlock(&data->common->dongle[data[current->id].need_b].lock);
                pthread_cond_broadcast(&data->common->coder_cond);
                
                while (data->common->who_s_turn != -1)
                {
                    pthread_cond_wait(&data->common->sheduler_cond,
                        &data->common->lock_queue);
                    }
                    
                    
                    // move_nth_to_last(&data->common->queue, i);
                    pop_n(&data->common->queue, i);
                    // print_node(data->common->queue);
                    
                }
                else
                {
                    pthread_cond_wait(&data->common->sheduler_cond, &data->common->lock_queue);
                    printf("\033[031mdead_lock\n\033[0m");
                }
            current = current->next;
            i++;
        }
        if (finish)
            break;
    }

    pthread_mutex_unlock(&data->common->lock_queue);
    
    return (NULL);
}