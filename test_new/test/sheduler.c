/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sheduler.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tsitoand <tsitoand@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 23:45:27 by tsitoand          #+#    #+#             */
/*   Updated: 2026/12/09 03:11:39 by tsitoand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	dongle_ready(t_coderdata *data, int id)
{
	t_dongle			*dongle;
	unsigned long long	cooldown;

	dongle = &data->common->dongle[id];
	cooldown = (unsigned long long)data->config->dongle_cooldown * 1000000ULL;
	if (!dongle->is_free)
		return (0);
	return (dongle->release_time == 0
		|| get_time() >= dongle->release_time + cooldown);
}

static unsigned long long	deadline(t_coderdata *data, int id)
{
	if (ft_strcmp(data->config->scheduler, "fifo") == 0)
		return (0);
	return (data[id].start_compilation
		+ (unsigned long long)data->config->time_burnout * 1000000ULL);
}

static int	pick_index(t_coderdata *data)
{
	t_node	*node;
	int		i;
	int		best;
	int		best_id;

	best = -1;
	best_id = -1;
	i = 0;
	node = data->common->queue;
	while (node)
	{
		if (dongle_ready(data, data[node->id].need_a)
			&& dongle_ready(data, data[node->id].need_b)
			&& (best < 0 || deadline(data, node->id) < deadline(data, best_id)))
		{
			best = i;
			best_id = node->id;
		}
		node = node->next;
		i++;
	}
	return (best);
}

static void	grant(t_coderdata *data, int i)
{
	t_node	*node;
	int		id;

	node = pop_n(&data->common->queue, i);
	id = node->id;
	free(node);
	data->common->dongle[data[id].need_a].is_free = 0;
	data->common->dongle[data[id].need_b].is_free = 0;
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

	data = (t_coderdata *)arg;
	pthread_mutex_lock(&data->common->lock_queue);
	while (ft_is_ok(data) && !all_done(data))
	{
		check_burnout(data);
		i = pick_index(data);
		if (i >= 0 && ft_is_ok(data))
			grant(data, i);
		else
		{
			pthread_mutex_unlock(&data->common->lock_queue);
			usleep(200);
			pthread_mutex_lock(&data->common->lock_queue);
		}
	}
	pthread_mutex_unlock(&data->common->lock_queue);
	return (NULL);
}
