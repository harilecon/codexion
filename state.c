/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   state.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tsitoand <tsitoand@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 08:25:44 by tsitoand          #+#    #+#             */
/*   Updated: 2026/12/11 19:39:24 by tsitoand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	ft_is_ok(t_coderdata *data)
{
	int	ok;

	pthread_mutex_lock(&data->common->lock_print);
	ok = data->common->all_is_ok;
	pthread_mutex_unlock(&data->common->lock_print);
	return (ok);
}

void	ft_print(t_coderdata *data, char *msg)
{
	unsigned long long	now;

	pthread_mutex_lock(&data->common->lock_print);
	if (data->common->all_is_ok)
	{
		now = get_time() - data->common->start_time;
		printf("%llu %d %s\n", now / 1000000ULL, data->range, msg);
	}
	pthread_mutex_unlock(&data->common->lock_print);
}

void	ft_burnout(t_coderdata *data, int id)
{
	unsigned long long	now;

	pthread_mutex_lock(&data->common->lock_print);
	if (data->common->all_is_ok)
	{
		data->common->all_is_ok = 0;
		now = get_time() - data->common->start_time;
		printf("%llu %d burned out\n", now / 1000000ULL, id + 1);
	}
	pthread_mutex_unlock(&data->common->lock_print);
}

void	ft_wake_all(t_coderdata *data)
{
	pthread_mutex_lock(&data->common->lock_queue);
	pthread_cond_broadcast(&data->common->coder_cond);
	pthread_cond_broadcast(&data->common->sheduler_cond);
	pthread_mutex_unlock(&data->common->lock_queue);
}

void	ft_sleep(t_coderdata *data, int duration)
{
	unsigned long long	now;
	unsigned long long	time_goal;
	unsigned long long	burnout;

	now = get_time();
	time_goal = now + (unsigned long long)duration * 1000000ULL;
	while (now < time_goal)
	{
		ft_usleep(time_goal - now);
		now = get_time();
		if (!ft_is_ok(data))
			return ;
		burnout = data->start_compilation
			+ (unsigned long long)data->config->time_burnout * 1000000ULL;
		if (!data->is_compiling && !data->done && now > burnout)
		{
			ft_burnout(data, data->id);
			ft_wake_all(data);
		}
	}
}
