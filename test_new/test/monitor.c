/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tsitoand <tsitoand@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 23:45:27 by tsitoand          #+#    #+#             */
/*   Updated: 2026/12/09 03:11:29 by tsitoand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	check_burnout(t_coderdata *data)
{
	int					k;
	unsigned long long	now;
	unsigned long long	limit;

	now = get_time();
	limit = (unsigned long long)data->config->time_burnout * 1000000ULL;
	k = 0;
	while (k < data->config->number_coders)
	{
		if (!data[k].is_compiling && !data[k].done
			&& now > data[k].start_compilation + limit)
		{
			ft_burnout(data, k);
			pthread_cond_broadcast(&data->common->coder_cond);
			return ;
		}
		k++;
	}
}

int	all_done(t_coderdata *data)
{
	int	k;

	k = 0;
	while (k < data->config->number_coders)
	{
		if (!data[k].done)
			return (0);
		k++;
	}
	return (1);
}
