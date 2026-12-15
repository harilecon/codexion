/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tsitoand <tsitoand@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 08:25:44 by tsitoand          #+#    #+#             */
/*   Updated: 2026/12/11 19:39:17 by tsitoand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	wait_turn(t_coderdata *data)
{
	int	got;

	got = 0;
	pthread_mutex_lock(&data->common->lock_queue);
	request_dongles(data);
	pthread_cond_signal(&data->common->sheduler_cond);
	while (!data->allowed && ft_is_ok(data))
		pthread_cond_wait(&data->common->coder_cond,
			&data->common->lock_queue);
	if (data->allowed)
	{
		data->allowed = 0;
		ft_take_dongle(data);
		got = 1;
	}
	pthread_mutex_unlock(&data->common->lock_queue);
	return (got);
}

static void	*single_coder(t_coderdata *data)
{
	ft_print(data, "has taken a dongle");
	while (ft_is_ok(data))
		ft_sleep(data, 1);
	return (NULL);
}

void	*routine(void *arg)
{
	t_coderdata	*data;

	data = (t_coderdata *)arg;
	if (data->config->number_coders == 1)
		return (single_coder(data));
	if (data->range % 2 == 0)
		usleep(1000);
	while (data->compile_finished < data->config->compiles_required)
	{
		if (!wait_turn(data))
			return (NULL);
		ft_compiling(data);
		ft_release_dongle(data);
		ft_debugging(data);
		ft_refactoring(data);
	}
	return (NULL);
}

int	start_coders(t_coderdata *data, pthread_t *thread, int *created)
{
	int	i;

	i = 0;
	*created = 0;
	while (i < data->config->number_coders)
	{
		if (pthread_create(&thread[i], NULL, routine, &data[i]) != 0)
		{
			fprintf(stderr, "Error: cannot create coder thread.\n");
			return (0);
		}
		(*created)++;
		i++;
	}
	return (1);
}

void	stop_threads(t_coderdata *data, pthread_t *thread, int created,
		pthread_t scheduler)
{
	int	i;

	i = 0;
	pthread_mutex_lock(&data->common->lock_print);
	data->common->all_is_ok = 0;
	pthread_mutex_unlock(&data->common->lock_print);
	pthread_mutex_lock(&data->common->lock_queue);
	pthread_cond_broadcast(&data->common->coder_cond);
	pthread_cond_broadcast(&data->common->sheduler_cond);
	pthread_mutex_unlock(&data->common->lock_queue);
	while (i < created)
		pthread_join(thread[i++], NULL);
	pthread_join(scheduler, NULL);
}
