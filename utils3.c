/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils3.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tsitoand <tsitoand@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 23:25:31 by tsitoand          #+#    #+#             */
/*   Updated: 2026/12/10 09:44:11 by tsitoand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	len_node(t_node *node)
{
	int	i;

	i = 0;
	while (node)
	{
		node = node->next;
		i++;
	}
	return (i);
}

void	print_node(t_node *head)
{
	printf("\033[33m");
	while (head)
	{
		printf("%d", head->id + 1);
		if (head->next)
			printf(" -> ");
		head = head->next;
	}
	printf("\033[0m");
	printf("\n");
}

void	rotate_node(t_node **address)
{
	append_node(address, pop_n(address, 0));
}

void	move_nth_to_last(t_node **address, int n)
{
	append_node(address, pop_n(address, n));
}
