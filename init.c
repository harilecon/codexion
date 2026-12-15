/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tsitoand <tsitoand@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 08:25:26 by tsitoand          #+#    #+#             */
/*   Updated: 2026/12/11 19:39:05 by tsitoand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	init_dongle(t_dongle *dongle, int i)
{
	dongle->dongle_id = i;
	dongle->is_free = 1;
	dongle->used = 0;
	dongle->size = 0;
	dongle->release_time = 0ULL;
	pthread_mutex_init(&dongle->lock, NULL);
}

static void	init_sync(t_common *common)
{
	common->all_is_ok = 1;
	common->who_s_turn = -1;
	common->start_time = get_time();
	pthread_mutex_init(&common->lock_queue, NULL);
	pthread_mutex_init(&common->lock_print, NULL);
	pthread_cond_init(&common->coder_cond, NULL);
	pthread_cond_init(&common->sheduler_cond, NULL);
}

static t_common	*init_common(t_config *config)
{
	t_common	*common;
	int			i;

	common = malloc(sizeof(t_common));
	if (!common)
		return (NULL);
	common->dongle = malloc(sizeof(t_dongle) * config->number_coders);
	if (!common->dongle)
	{
		free(common);
		return (NULL);
	}
	i = 0;
	while (i < config->number_coders)
	{
		init_dongle(&common->dongle[i], i);
		i++;
	}
	init_sync(common);
	return (common);
}

static void	init_coder(t_coderdata *data, int i)
{
	data->id = i;
	data->range = i + 1;
	data->need_a = i;
	data->need_b = (i + 1) % data->config->number_coders;
	data->done = (data->config->compiles_required == 0);
	data->allowed = 0;
	data->is_compiling = 0;
	data->compile_finished = 0;
	data->start_compilation = data->common->start_time;
}

t_coderdata	*set_value(t_coderdata *data, t_config *config)
{
	t_common	*common;
	int			i;

	if ((size_t)config->number_coders > SIZE_MAX / sizeof(t_dongle)
		|| (size_t)config->number_coders > SIZE_MAX / sizeof(t_coderdata))
		return (NULL);
	common = init_common(config);
	if (!common)
		return (NULL);
	data = malloc(sizeof(t_coderdata) * config->number_coders);
	if (!data)
	{
		i = 0;
		while (i < config->number_coders)
		{
			pthread_mutex_destroy(&common->dongle[i].lock);
			i++;
		}
		pthread_mutex_destroy(&common->lock_queue);
		pthread_mutex_destroy(&common->lock_print);
		pthread_cond_destroy(&common->coder_cond);
		pthread_cond_destroy(&common->sheduler_cond);
		free(common->dongle);
		free(common);
		return (NULL);
	}
	i = 0;
	while (i < config->number_coders)
	{
		data[i].common = common;
		data[i].config = config;
		init_coder(&data[i], i);
		i++;
	}
	return (data);
}
