/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tsitoand <tsitoand@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 08:25:26 by tsitoand          #+#    #+#             */
/*   Updated: 2026/12/16 09:33:19 by tsitoand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	clean_all(t_coderdata *data, pthread_t *thread)
{
	int	i;

	i = 0;
	while (i < data->config->number_coders)
	{
		pthread_mutex_destroy(&data->common->dongle[i].lock);
		i++;
	}
	pthread_mutex_destroy(&data->common->lock_queue);
	pthread_mutex_destroy(&data->common->lock_print);
	pthread_cond_destroy(&data->common->coder_cond);
	pthread_cond_destroy(&data->common->sheduler_cond);
	free(data->common->dongle);
	free(data->common);
	free(data->config);
	free(data);
	free(thread);
}

static void	run(t_coderdata *data, pthread_t *thread)
{
	pthread_t	sheduler;
	int			i;

	pthread_create(&sheduler, NULL, sheduling, data);
	i = 0;
	while (i < data->config->number_coders)
	{
		pthread_create(&thread[i], NULL, routine, &data[i]);
		i++;
	}
	i = 0;
	while (i < data->config->number_coders)
	{
		pthread_join(thread[i], NULL);
		i++;
	}
	pthread_join(sheduler, NULL);
}

static int	msg(void)
{
	printf("./codexion {number_of_coders} {time_to_burnout} "
		"{time_to_compile} {time_to_debug} {time_to_refactor} "
		"{number_of_compiles_required} {dongle_cooldown} "
		"[fifo | edf]\n");
	return (-1);
}

int	main(int argc, char **argv)
{
	t_coderdata	*data;
	t_config	*config;
	pthread_t	*thread;

	data = NULL;
	config = validate_input(argc, argv);
	if (!config)
		return (msg());
	data = set_value(data, config);
	if (!data)
	{
		free(config);
		return (printf("error initialisation data\n"), 1);
	}
	thread = malloc(sizeof(pthread_t) * config->number_coders);
	if (!thread)
	{
		clean_all(data, NULL);
		return (printf("error creating thread\n"), 1);
	}
	run(data, thread);
	clean_all(data, thread);
	return (0);
}
