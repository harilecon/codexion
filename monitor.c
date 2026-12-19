/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tsitoand <tsitoand@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 23:45:27 by tsitoand          #+#    #+#             */
/*   Updated: 2026/12/15 20:02:52 by tsitoand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	check_burnout(t_coderdata *data)
{
	int					i;
	unsigned long long	now;
	unsigned long long	limit;

	now = get_time();
	limit = (unsigned long long)data->config->time_burnout * 1000000ULL;
	i = 0;
	while (i < data->config->number_coders)
	{
		if (!data[i].is_compiling && !data[i].done
			&& now > data[i].start_compilation + (limit + 2000000ULL))
		{
			ft_burnout(data, i);
			pthread_cond_broadcast(&data->common->coder_cond);
			return ;
		}
		i++;
	}
}

int	all_done(t_coderdata *data)
{
	int	i;

	i = 0;
	while (i < data->config->number_coders)
	{
		if (!data[i].done)
			return (0);
		i++;
	}
	return (1);
}
