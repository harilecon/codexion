/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   priority.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tsitoand <tsitoand@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 23:45:27 by tsitoand          #+#    #+#             */
/*   Updated: 2026/12/11 19:39:20 by tsitoand         ###   ########.fr       */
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

static void	push_request(t_coderdata *all, int d, int id)
{
	t_dongle	*dongle;

	dongle = &all->common->dongle[d];
	dongle->queue[dongle->size] = id;
	if (dongle->size == 1
		&& deadline(all, id) < deadline(all, dongle->queue[0]))
	{
		dongle->queue[1] = dongle->queue[0];
		dongle->queue[0] = id;
	}
	dongle->size++;
}

void	request_dongles(t_coderdata *coder)
{
	t_coderdata	*all;

	all = coder - coder->id;
	push_request(all, coder->need_a, coder->id);
	push_request(all, coder->need_b, coder->id);
}

int	can_grant(t_coderdata *data, int id)
{
	t_dongle	*a;
	t_dongle	*b;

	a = &data->common->dongle[data[id].need_a];
	b = &data->common->dongle[data[id].need_b];
	return (a->size && a->queue[0] == id && b->size && b->queue[0] == id
		&& dongle_ready(data, data[id].need_a)
		&& dongle_ready(data, data[id].need_b));
}
