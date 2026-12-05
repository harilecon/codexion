/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sheduler.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tsitoand <tsitoand@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 23:45:27 by tsitoand          #+#    #+#             */
/*   Updated: 2026/12/05 00:56:39 by tsitoand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"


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
    
    while (data->common->all_is_ok)
    {
        current = data->common->queue;
        
        i = 0;
        while (current)
        {
                
            if (data->common->dongle[data[current->id].need_a].is_free
                && data->common->dongle[data[current->id].need_b].is_free
                && !data[current->id].allowed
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

                    
                move_nth_to_last(&data->common->queue, i);
                    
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