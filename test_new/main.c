/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tsitoand <tsitoand@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 08:25:26 by tsitoand          #+#    #+#             */
/*   Updated: 2026/11/30 23:45:06 by tsitoand         ###   ########.fr       */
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
		data[i].common->dongle[i].dongle_id = i+1;
		data[i].common->dongle[i].is_free = 1;
		data[i].id = i + 1;
		data[i].config = config;
		data[i].compile_finished = 0;
		pthread_mutex_init(&common->dongle[i].lock, NULL);
		i++;
	}
	
	common->all_is_ok = 1;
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

	
	while (i < config->number_coders)
	{
			pthread_create(&thread[i], NULL, routine, &data[i]);
			pthread_join(thread[i], NULL);
			i++;
	}
		
	i = 0;
	while (i < config->number_coders)
	{
			pthread_join(thread[i], NULL);
			i++;
	}

	i = 0;
	while (i < config->number_coders)
	{
		pthread_mutex_destroy(&data[i].common->dongle[i].lock);
		i++;
	}


	pthread_cond_destroy(&data[0].common->coder_cond);
	pthread_cond_destroy(&data[0].common->sheduler_cond);
	free(thread);
	free(config);
	free(data[0].common->dongle);
	free(data->common);
	free(data);
	return (0);
}