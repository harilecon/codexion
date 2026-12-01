/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sheduler.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tsitoand <tsitoand@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 23:45:27 by tsitoand          #+#    #+#             */
/*   Updated: 2026/12/01 17:26:05 by tsitoand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"


void *sheduling(void *arg)
{
    t_coderdata *data;
    t_node      *current;
    
    data = (t_coderdata *)arg;
    printf("hello?\n");

    pthread_mutex_lock(&data->common->lock_queue);

    while (len_node(data->common->queue)
        < data->config->number_coders)
        pthread_cond_wait(&data->common->sheduler_cond,
            &data->common->lock_queue);

    while (data->common->all_is_ok)
    {
        current = data->common->queue;
        

        while (current)
        {
            // Attendre qu'aucun autre codeur ne soit en cours.
            while (data->common->who_s_turn != -1)
                pthread_cond_wait(&data->common->sheduler_cond,
                    &data->common->lock_queue);

            // Vérifier si les deux dongles sont libres.
            // if (/* les deux dongles sont libres */)
            // {
            //     // Réserver les deux dongles.
            //     // pthread_mutex_lock(...);

            //     data->common->who_s_turn = current->id;

            //     pthread_cond_broadcast(&data->common->coder_cond);

            //     // Attendre la fin du codeur.
            //     while (data->common->who_s_turn != -1)
            //         pthread_cond_wait(&data->common->sheduler_cond,
            //             &data->common->lock_queue);

            //     // Déplacer le codeur à la fin de la queue.
            //     // Utiliser ta fonction utilitaire.
            // }
            current = current->next;
        }
    }

    pthread_mutex_unlock(&data->common->lock_queue);
    return (NULL);
}