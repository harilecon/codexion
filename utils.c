/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test2.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tsitoand <tsitoand@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/27 15:01:14 by tsitoand          #+#    #+#             */
/*   Updated: 2026/11/16 13:51:08 by tsitoand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <stdio.h>
#include "codexion.h"

t_heap *create_node(int id)
{
	t_heap			*tmp;
	struct timespec	*time_now;

	tmp = NULL;
	tmp = malloc(sizeof(t_heap));
	if (!tmp)
		return (NULL);
	
	tmp->next = NULL;
	tmp->id = id;
	tmp->cycle_count = 0;
	// clock_gettime(CLOCK_MONOTONIC, time_now);
	// tmp->start_count_nano = (unsigned long long)time_now->tv_sec * 1000000000ULL + (unsigned long long)time_now->tv_nsec;

	return (tmp);
}

void print_heap(t_heap *heap)
{
	if (!heap)
		return;

	while(heap)
	{
		printf("%d\n", heap->id);
		heap = heap->next;
	}
}

void free_heap(t_heap *heap)
{
	t_heap *tmp;

	tmp = NULL;
	if (!heap)
		return;
	while(heap)
	{
		tmp = heap->next;
		free(heap);
		heap = tmp;
	}
}

void append_node(t_heap **node, t_heap *new)
{
	t_heap *tmp;
	t_heap *current;

	tmp = NULL;
	current = NULL;

	if  (!new)
		return;
	
	current = *node;
	if (!current)
	{
		*node = new;
		new->next = NULL;
		return;
	}
	tmp = *node;
	while (tmp->next)
		tmp = tmp->next;
	tmp->next = new;
	new->next = NULL;
}

void rotate(t_heap **heap)
{
	t_heap *first;
	t_heap *last;

	if (!heap || !*heap || !(*heap)->next)
		return;
	first = *heap;
	last = first;
	while (last->next)
		last = last->next;
	*heap = first->next;
	first->next = NULL;
	last->next = first;
}

t_heap *pop_front(t_heap **heap)
{
	t_heap *first;

	if (!heap || !*heap)
		return (NULL);
	first = *heap;
	*heap = first->next;
	first->next = NULL;
	return (first);
}

t_heap	*take_n_em_element(int n, t_heap **heap)
{
	t_heap	*previous;
	t_heap	*current;
	int		i;

	if (!heap || !*heap || n < 1)
		return (NULL);
	previous = NULL;
	current = *heap;
	i = 1;
	while (current && i < n)
	{
		previous = current;
		current = current->next;
		i++;
	}
	if (!current)
		return (NULL);
	if (!previous)
		*heap = current->next;
	else
		previous->next = current->next;
	current->next = NULL;
	return (current);
}


// int main(void)
// {
// 	t_heap *heap;
	
// 	heap = NULL;
// 	append_node(&heap, create_node(0));
// 	append_node(&heap, create_node(1));
// 	append_node(&heap, create_node(2));
// 	append_node(&heap, create_node(3));
// 	append_node(&heap, create_node(4));
// 	append_node(&heap, create_node(5));
// 	printf("%d\n", take_n_em_element(2, &heap)->id);
// 	print_heap(heap);
// 	free_heap(heap);
	
// 	return (0);
// }