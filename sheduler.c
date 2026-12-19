/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sheduler.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tsitoand <tsitoand@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 23:45:27 by tsitoand          #+#    #+#             */
/*   Updated: 2026/12/19 09:13:53 by tsitoand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	all_queued(t_coderdata *data)
{
	int	i;
	int	total;

	i = 0;
	total = 0;
	while (i < data->config->number_coders)
	{
		total += data->common->dongle[i].size;
		i++;
	}
	return (total == 2 * data->config->number_coders);
}

static void	pop_head(t_dongle *dongle)
{
	dongle->queue[0] = dongle->queue[1];
	dongle->size--;
	dongle->is_free = 0;
}

static int	pick_coder(t_coderdata *data, int k)
{
	int	id;

	while (k == 0 && ft_is_ok(data) && !all_queued(data))
		pthread_cond_wait(&data->common->sheduler_cond,
			&data->common->lock_queue);
	id = 0;
	if (k == 0)
		data->common->start_time = get_time();
	while (id < data->config->number_coders)
	{
		if (can_grant(data, id))
			return (id);
		id++;
	}
	return (-1);
}

static void	grant(t_coderdata *data, int id)
{
	pop_head(&data->common->dongle[data[id].need_a]);
	pop_head(&data->common->dongle[data[id].need_b]);
	data->common->who_s_turn = id;
	data[id].allowed = 1;
	pthread_cond_broadcast(&data->common->coder_cond);
	while (data->common->who_s_turn != -1 && ft_is_ok(data))
		pthread_cond_wait(&data->common->sheduler_cond,
			&data->common->lock_queue);
}

void	*sheduling(void *arg)
{
	t_coderdata	*data;
	int			i;
	int			k;

	k = 0;
	data = (t_coderdata *)arg;
	pthread_mutex_lock(&data->common->lock_queue);
	while (ft_is_ok(data) && !all_done(data))
	{
		check_burnout(data);
		i = pick_coder(data, k);
		if (i >= 0 && ft_is_ok(data))
		{
			grant(data, i);
		}
		else
		{
			pthread_mutex_unlock(&data->common->lock_queue);
			usleep(200);
			pthread_mutex_lock(&data->common->lock_queue);
		}
		k++;
	}
	pthread_mutex_unlock(&data->common->lock_queue);
	return (NULL);
}
