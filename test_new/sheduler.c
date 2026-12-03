/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sheduler.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tsitoand <tsitoand@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 23:45:27 by tsitoand          #+#    #+#             */
/*   Updated: 2026/12/03 14:17:47 by tsitoand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"


void *sheduling(void *arg)
{
    int test = 0;
    int k = 0;
    int finish = 0;
    t_coderdata *data;
    t_node      *current;
    int         i;
    
    i = 0;
    data = (t_coderdata *)arg;
    // printf("hello?\n");
    
    pthread_mutex_lock(&data->common->lock_queue);

    // printf("hello world %d \n", data->config->number_coders);

    while (len_node(data->common->queue) < data->config->number_coders)
    {
        pthread_cond_wait(&data->common->sheduler_cond, &data->common->lock_queue);
    }
    print_node(data->common->queue);
    // printf("we got a probleme %d %d\n", len_node(data->common->queue), data->config->number_coders);
    
    while (data->common->all_is_ok)
    {

        current = data->common->queue;
        
        
        
        // if (data[current->id].compile_finished == data->config->compiles_required - 1)
        //     finish++;
        
        // if (finish)
        // {
            
        //     break;
        // }
        
        i = 0;
        while (current)
        {
            // if (data[current->id].done)
            // finish++;
            
            // if (finish == data->config->number_coders)
            // {
            //     pthread_mutex_unlock(&data->common->lock_queue);
            //     return NULL;
            // }
            
            
            // while (data->common->who_s_turn != -1)
            // {
                //     // printf("waiting next coder\n");
                //     pthread_cond_wait(&data->common->sheduler_cond,
                //         &data->common->lock_queue);
                // }
                
                
            if (data->common->dongle[data[current->id].need_a].is_free
                && data->common->dongle[data[current->id].need_b].is_free
                && !data[current->id].allowed
                )
            {
                test = 1;
                
                data->common->who_s_turn = current->id;
                data[current->id].allowed = 1;
                
				pthread_mutex_lock(&data->common->dongle[data[current->id].need_a].lock);
				data->common->dongle[data[current->id].need_a].is_free = 0;
				pthread_mutex_unlock(&data->common->dongle[data[current->id].need_a].lock);
                
                
				pthread_mutex_lock(&data->common->dongle[data[current->id].need_b].lock);
				data->common->dongle[data[current->id].need_b].is_free = 0;
				pthread_mutex_unlock(&data->common->dongle[data[current->id].need_b].lock);
                
                // pthread_mutex_lock(...);
                
                // printf("\nit's %d turn\n", data->common->who_s_turn);
                // printf("lock : %d\n", data[current->id].need_a);
                // printf("lock : %d\n", data[current->id].need_b);
                // printf("\033[031mtime to wakeup\033[0m\n");
                pthread_cond_broadcast(&data->common->coder_cond);
                // printf("\033[33m reserve mutex\033[0m\n");
                
                // Attendre la fin du codeur.
                while (data->common->who_s_turn != -1)
                {
                    pthread_cond_wait(&data->common->sheduler_cond,
                        &data->common->lock_queue);
                }
                // printf("\033[031mnext\033[0m\n");
                    
                move_nth_to_last(&data->common->queue, i);
                    
                }
                if (!test)
                {
                    // printf("\ncan't go %d\n", current->id);
                    // printf("need %d = %d\n", data[current->id].need_a, data->common->dongle[data[current->id].need_a].is_free);
                    // printf("need %d = %d\n", data[current->id].need_b, data->common->dongle[data[current->id].need_b].is_free);
                }
                // printf("i'm i stuck threre?\n");
                test = 0;
            current = current->next;
            i++;
            // sleep(1);
        }
        if (finish)
            break;
        // break;
    }
    // printf("fuck %d\n", i);
    // print_node(data->common->queue);
    pthread_mutex_unlock(&data->common->lock_queue);
    
    return (NULL);
}