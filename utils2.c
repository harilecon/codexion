/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tsitoand <tsitoand@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 23:25:31 by tsitoand          #+#    #+#             */
/*   Updated: 2026/12/15 07:55:42 by tsitoand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

t_node	*append_node(t_node **address, t_node *new)
{
	t_node	*tmp;

	if (!address || !new)
		return (NULL);
	if (!*address)
	{
		*address = new;
		return (new);
	}
	tmp = *address;
	while (tmp->next)
		tmp = tmp->next;
	tmp->next = new;
	return (new);
}

t_node	*pop_n(t_node **address, int n)
{
	t_node	*prev;
	t_node	*target;
	int		i;

	if (!address || !*address || n < 0)
		return (NULL);
	prev = NULL;
	target = *address;
	i = 0;
	while (target && i++ < n)
	{
		prev = target;
		target = target->next;
	}
	if (!target)
		return (NULL);
	if (prev)
		prev->next = target->next;
	else
		*address = target->next;
	target->next = NULL;
	return (target);
}

void	destroy_common(t_common *common, int count)
{
	int	i;

	i = 0;
	while (i < count)
		pthread_mutex_destroy(&common->dongle[i++].lock);
	pthread_mutex_destroy(&common->lock_queue);
	pthread_mutex_destroy(&common->lock_print);
	pthread_cond_destroy(&common->coder_cond);
	pthread_cond_destroy(&common->sheduler_cond);
	free(common->dongle);
	free(common);
}
