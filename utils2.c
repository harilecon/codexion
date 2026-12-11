/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tsitoand <tsitoand@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 23:25:31 by tsitoand          #+#    #+#             */
/*   Updated: 2026/12/09 03:11:46 by tsitoand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

t_node	*new_node(int id)
{
	t_node	*node;

	node = malloc(sizeof(t_node));
	if (!node)
		return (NULL);
	node->id = id;
	node->next = NULL;
	return (node);
}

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

int	is_in_list(t_node *head, int id)
{
	while (head)
	{
		if (head->id == id)
			return (1);
		head = head->next;
	}
	return (0);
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

void	free_node(t_node **address)
{
	t_node	*tmp;
	t_node	*node;

	node = *address;
	while (node)
	{
		tmp = node->next;
		free(node);
		node = tmp;
	}
	*address = NULL;
}
