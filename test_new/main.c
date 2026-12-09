/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tsitoand <tsitoand@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 08:25:26 by tsitoand          #+#    #+#             */
/*   Updated: 2026/12/08 15:43:01 by tsitoand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"


t_coderdata	*set_value(t_coderdata *data, t_config *config)
{
	int			i;
	t_common	*common;


	common = malloc(sizeof(t_common));
	if (!common)
		return NULL;

	common->dongle = NULL;
	common->queue = NULL;
	common->all_is_ok = 1;
	common->who_s_turn = -1;
	common->start_time = 0;

	i = 0;
	common->dongle = malloc((sizeof(t_dongle) * config->number_coders));
	data = malloc(sizeof(t_coderdata) * config->number_coders);

	if (!common->dongle || !data)
	{
		free(common->dongle);
		free(data);
		return (NULL);
	}

	while (i < config->number_coders)
	{
		data[i].common = common;
		data[i].common->dongle[i].dongle_id = i;
		data[i].common->dongle[i].is_free = 1;
		data[i].common->dongle[i].used = 0;
		data[i].common->dongle[i].release_time = 0ULL;
		data[i].id = i;
		data[i].allowed = 0;
		data[i].is_compiling = 0;
		data[i].done = 0;
		data[i].config = config;
		data[i].compile_finished = 0;

		data[i].need_a = i;
		data[i].need_b = (i + 1) % config->number_coders;
		// printf("\npour %d\n", i);
		// printf("initialisation = %d\n", i);
		// printf("initialisation = %d\n", (i + 1) % config->number_coders);
		// sleep(2);
		pthread_mutex_init(&common->dongle[i].lock, NULL);
		i++;
	}
	

	pthread_mutex_init(&common->lock_queue, NULL);
	pthread_cond_init(&common->coder_cond, NULL);
	pthread_cond_init(&common->sheduler_cond, NULL);

	return (data);
}

int main(int argc, char **argv)
{
	int				i;
	t_coderdata		*data;
	t_config		*config;
	pthread_t		*thread;
	pthread_t		sheduler;
	struct timespec	time_now;
	

	i = 0;
	data = NULL;
	config = validate_input(argc, argv);
	if (!config)
	{
		free(config);
		printf("error creating data\n");
		return -1;
	}
	thread = NULL;
	thread = malloc(sizeof(pthread_t) * config->number_coders);
	
	if (!thread)
	{
		free(thread);
		free(data);
		printf("clean and kill\n");
		return (-1);
	}
	data = set_value(data, config);
	if (!data)
	{
		printf("error initialisation data\n");
		return (-1);
	}
	
		clock_gettime(CLOCK_MONOTONIC, &time_now);
		data[0].common->start_time =(unsigned long long)time_now.tv_sec * 1000000000ULL + (unsigned long long)time_now.tv_nsec;

	i = 0;
	// while (i < data->config->number_coders)
	// {
	// 	printf("id = %d\n", data[i].id);
	// 	printf("A = %d --> %d\n", data[i].need_a , data->common->dongle[i].is_free);
	// 	printf("B = %d --> %d\n\n", data[i].need_b , data->common->dongle[i].is_free);
	// 	i++;
	// }
	pthread_create(&sheduler, NULL, sheduling, data);
	while (i < config->number_coders)
	{
			pthread_create(&thread[i], NULL, routine, &data[i]);
			i++;
		}
		
		i = 0; 
	while (i < config->number_coders)
	{
		pthread_join(thread[i], NULL);
		i++;
	}

	
	pthread_join(sheduler, NULL);
	// printf("harimino\n");
	i = 0;
	while (i < config->number_coders)
	{
		pthread_mutex_destroy(&data[i].common->dongle[i].lock);
		i++;
	}


	pthread_cond_destroy(&data[0].common->coder_cond);
	pthread_cond_destroy(&data[0].common->sheduler_cond);
	free_node(&data->common->queue);
	free(thread);
	free(data->config);
	// free(config);
	free(data->common->dongle);
	free(data->common);
	free(data);
	return (0);
}