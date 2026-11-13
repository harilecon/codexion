/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tsitoand <tsitoand@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/07 11:07:28 by tsitoand          #+#    #+#             */
/*   Updated: 2026/11/09 14:43:44 by tsitoand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <stdlib.h>

struct data_t
{
	struct  data_t *next;
	int data;	
};



void print_list_element(struct data_t *node)
{
	while (node)
	{
		printf("%d\n", node->data);
		node = node->next;
	}
}

struct data_t *new_node(int data)
{
	struct  data_t *new;

	new = NULL;
	new = malloc(sizeof(struct data_t));
	new->next = NULL;
	new->data = data;

	return new;
}

void free_node(struct data_t *node)
{
	struct data_t *tmp;

	tmp = NULL;
	if (!node)
		return;

	while(node)
	{
		tmp = node->next;
		free(node);
		node = tmp;
	}
}

int count_node(struct data_t *node)
{
	int	i;

	i = 0;
	while(node)
	{
		node = node->next;
		i++;
	}
	return (i);
}

struct data_t *get_n_element(int n, struct data_t *node)
{
	struct data_t	**tmp;
	struct data_t	*the_node;
	struct data_t	*prev_node;
	int				i;

	i = 0;
	if (n == 0)
	{
		
		return;
	} 
	while(node)
	{
		if (i == n)
			break; 
		node = node->next;
		i++;
	}
	the_node = node;
	
	tmp = &node;
	

	return NULL;
}

struct data_t *append_node(struct data_t *new_node, struct data_t *node)
{
	struct data_t *tmp;
	
	tmp = NULL;
	if (!node)
		return (NULL);
	
	if (!node->next)
	{
		tmp = node;
		node->next = new_node;
		return tmp;
	}
	tmp = node;
	while (node->next)
		node = node->next;

	node->next = new_node;
	return tmp;
}

int main(void)
{
	struct data_t *node;
	// node = new_node(42);
	node = new_node(42);
	node = append_node(new_node(43), node);
	node = append_node(new_node(44), node);
	node = append_node(new_node(45), node);
	node = append_node(new_node(46), node);
	node = append_node(new_node(47), node);
	if (!node)
		return (-1);
	print_list_element(node);
	printf("\nnode_len = %d\n", count_node(node));
	free_node(node);
	return (0);
}