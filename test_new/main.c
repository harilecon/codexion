/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tsitoand <tsitoand@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 08:25:26 by tsitoand          #+#    #+#             */
/*   Updated: 2026/11/29 13:26:46 by tsitoand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"


t_data	*set_value(t_data *data)
{
	int	i;

	i = 0;
	data->coder = NULL;
	data->dongle = NULL;
	data->coder = malloc(sizeof(t_coderdata) * data->config->number_coders);
	data->dongle = malloc(sizeof(t_dongle) * data->config->number_coders);
	
	if (!data->dongle || !data->coder)
		return (NULL);
	
	while (i < data->config->number_coders)
	{
		data->coder[i].id = i + 1;
		data->coder[i].compile_finished = 0;
		data->dongle[i].dongle_id = i + 1;
		data->dongle[i].dongle_id = 1;
		pthread_mutex_init(&data->dongle[i].lock, NULL);
		i++;
	}
	// data->coder->config = data->config;
	data->all_is_ok = 1;
	pthread_cond_init(&data->coder_cond, NULL);
	pthread_mutex_init(&data->lock, NULL);
	return (data);
}

int main(int argc, char **argv)
{
	int			i;
	t_data		data;
	pthread_t	*thread;

	i = 0;
	data.config = validate_input(argc, argv);
	if (!data.config)
		return -1;

	thread = NULL;
	thread = malloc(sizeof(pthread_t) * data.config->number_coders);

	if (!set_value(&data))
	{
		printf("error initialisation data\n");
		return (-1);
	}
	
	while (i < data.config->number_coders)
	{
		data.coder[i].id = i + 1;
		data.coder[i].config = data.config;
		// printf("%d\n",data.coder->config->compiles_required);
		pthread_create(&thread[i], NULL, routine, &data.coder[i]);
		i++;
	}

	i = 0;

	while (i < data.config->number_coders)
	{
		pthread_join(thread[i], NULL);
		i++;
	}

	i = 0;
	while (i < data.config->number_coders)
	{
		pthread_mutex_destroy(&data.dongle[i].lock);
		i++;
	}
	pthread_cond_destroy(&data.coder_cond);
	pthread_mutex_destroy(&data.lock);
	free(thread);
	free(data.config);
	free(data.dongle);
	free(data.coder);
	return (0);
}