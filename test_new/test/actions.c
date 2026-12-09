/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   actions.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tsitoand <tsitoand@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 08:25:44 by tsitoand          #+#    #+#             */
/*   Updated: 2026/12/09 03:11:10 by tsitoand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	ft_compiling(t_coderdata *data, int id)
{
	ft_print(data, id, "is compiling");
	ft_sleep(data, data->config->time_compile);
}

void	ft_take_dongle(t_coderdata *data, int id)
{
	t_dongle	*dongle;
	int			first;
	int			second;

	dongle = data->common->dongle;
	first = data->need_a;
	second = data->need_b;
	if (first > second)
	{
		first = data->need_b;
		second = data->need_a;
	}
	pthread_mutex_lock(&dongle[first].lock);
	ft_print(data, id, "has taken a dongle");
	pthread_mutex_lock(&dongle[second].lock);
	ft_print(data, id, "has taken a dongle");
	data->is_compiling = 1;
	data->start_compilation = get_time();
	data->common->who_s_turn = -1;
	pthread_cond_signal(&data->common->sheduler_cond);
}

void	ft_release_dongle(t_coderdata *data, int id)
{
	t_dongle			*dongle;
	unsigned long long	now;

	(void)id;
	now = get_time();
	dongle = data->common->dongle;
	pthread_mutex_unlock(&dongle[data->need_a].lock);
	pthread_mutex_unlock(&dongle[data->need_b].lock);
	pthread_mutex_lock(&data->common->lock_queue);
	dongle[data->need_a].release_time = now;
	dongle[data->need_b].release_time = now;
	dongle[data->need_a].used++;
	dongle[data->need_b].used++;
	dongle[data->need_a].is_free = 1;
	dongle[data->need_b].is_free = 1;
	data->is_compiling = 0;
	data->compile_finished++;
	if (data->compile_finished >= data->config->compiles_required)
		data->done = 1;
	pthread_mutex_unlock(&data->common->lock_queue);
}

void	ft_debugging(t_coderdata *data, int id)
{
	ft_print(data, id, "is debugging");
	ft_sleep(data, data->config->time_debug);
}

void	ft_refactoring(t_coderdata *data, int id)
{
	ft_print(data, id, "is refactoring");
	ft_sleep(data, data->config->time_refactor);
}
