/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tsitoand <tsitoand@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 08:25:26 by tsitoand          #+#    #+#             */
/*   Updated: 2026/12/14 13:35:46 by tsitoand         ###   ########.fr       */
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

static int	run(t_coderdata *data, pthread_t *thread)
{
	pthread_t	sheduler;
	int			created;
	int			i;

	if (pthread_create(&sheduler, NULL, sheduling, data) != 0)
		return (fprintf(stderr, "Error: cannot create scheduler thread.\n"), 1);
	if (!start_coders(data, thread, &created))
		return (stop_threads(data, thread, created, sheduler), 1);
	i = 0;
	while (i < created)
		pthread_join(thread[i++], NULL);
	pthread_join(sheduler, NULL);
	return (0);
}

static int	msg(void)
{
	fprintf(stderr, "Error: invalid arguments.\n");
	fprintf(stderr, "Usage: ./codexion {number_of_coders} {time_to_burnout} "
		"{time_to_compile} {time_to_debug} {time_to_refactor} "
		"{number_of_compiles_required} {dongle_cooldown} [fifo | edf]\n");
	return (1);
}

static int	initialize_and_run(t_config *config)
{
	t_coderdata	*data;
	pthread_t	*thread;
	int			status;

	data = set_value(NULL, config);
	if (!data)
	{
		free(config);
		return (fprintf(stderr,
				"Error: cannot initialize simulation data.\n"), 1);
	}
	thread = malloc(sizeof(pthread_t) * config->number_coders);
	if (!thread)
	{
		clean_all(data, NULL);
		return (fprintf(stderr,
				"Error: cannot allocate thread handles.\n"), 1);
	}
	status = run(data, thread);
	clean_all(data, thread);
	return (status);
}

int	main(int argc, char **argv)
{
	t_config	*config;

	config = validate_input(argc, argv);
	if (!config)
		return (msg());
	return (initialize_and_run(config));
}
