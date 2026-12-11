/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tsitoand <tsitoand@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 08:25:44 by tsitoand          #+#    #+#             */
/*   Updated: 2026/12/10 09:51:21 by tsitoand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	wait_turn(t_coderdata *data)
{
	int	got;

	got = 0;
	pthread_mutex_lock(&data->common->lock_queue);
	if (!is_in_list(data->common->queue, data->id))
	{
		append_node(&data->common->queue, new_node(data->id));
		pthread_cond_signal(&data->common->sheduler_cond);
	}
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
