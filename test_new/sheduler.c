/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sheduler.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tsitoand <tsitoand@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 23:45:27 by tsitoand          #+#    #+#             */
/*   Updated: 2026/12/02 19:36:28 by tsitoand         ###   ########.fr       */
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
    
    while (len_node(data->common->queue) < data->config->number_coders)
    {
        pthread_cond_wait(&data->common->sheduler_cond, &data->common->lock_queue);
    }
    
    
    while (data->common->all_is_ok)
    {
        
        // printf("\n\n\n\n");
        
        current = data->common->queue;
        
        // printf("\033[031mid = %d\n\n", current->id); 
        // for (int k = 0 ; k < data->config->number_coders; k++)
        // {
        //     printf("\033[031m%d = %d\n", k, data[k].compile_finished);
        // }
        // printf("\n\n\033[0m");
        
        if (data[current->id].compile_finished == data->config->compiles_required - 1)
            finish++;
        
        if (finish)
        {
            
            break;
        }
        printf("\033[033mfinish = %d\n\033[0m", finish);

        // printf("\033[031m################################\033[0m\n");

        
        print_node(current);
        i = 0;
        while (current)
        {
            if (data[current->id].done)
            finish++;
            
            if (finish == data->config->number_coders)
            {
                pthread_mutex_unlock(&data->common->lock_queue);
                return NULL;
            }
            
            
            // printf("\033[32mdone = %d\nneed = %d\n\033[0m", finish, data->config->number_coders);
            while (data->common->who_s_turn != -1)
            {
                printf("waiting next coder\n");
                pthread_cond_wait(&data->common->sheduler_cond,
                    &data->common->lock_queue);
            }
 
            
            if (data->common->dongle[data[current->id].need_a].is_free && data->common->dongle[data[current->id].need_b].is_free)
            {
                test = 1;

                data->common->who_s_turn = current->id;

                data->common->dongle[data[current->id].need_a].is_free = 0;
                data->common->dongle[data[current->id].need_b].is_free = 0;
                
                // pthread_mutex_lock(...);

                printf("\nit's %d turn\n", data->common->who_s_turn);
                printf("lock : %d\n", data[current->id].need_a);
                printf("lock : %d\n", data[current->id].need_b);
                
                pthread_cond_broadcast(&data->common->coder_cond);

                // Attendre la fin du codeur.
                while (data->common->who_s_turn != -1)
                {
                    pthread_cond_wait(&data->common->sheduler_cond,
                        &data->common->lock_queue);
                }

                move_nth_to_last(&data->common->queue, i);
                    
                }
                if (!test)
                {
                    printf("\ncan't go %d\n", current->id);
                    printf("need %d = %d\n", data[current->id].need_a, data->common->dongle[data[current->id].need_a].is_free);
                    printf("need %d = %d\n", data[current->id].need_b, data->common->dongle[data[current->id].need_b].is_free);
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
    printf("fuck %d\n", i);
    print_node(data->common->queue);
    pthread_mutex_unlock(&data->common->lock_queue);
    
    return (NULL);
}