/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tsitoand <tsitoand@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 23:25:31 by tsitoand          #+#    #+#             */
/*   Updated: 2026/12/08 13:51:46 by tsitoand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

t_node *new_node(int id)
{
	t_node	*node;

	node = NULL;
	node = malloc(sizeof(t_node));
	
	if(!node)
		return (NULL);
	
	node->id = id;
	node->next = NULL;

	return (node);
}

t_node *append_node(t_node **address, t_node *new)
{
    t_node  *tmp;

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


void print_node(t_node *head)
{
    while (head)
    {
        printf("%d", head->id);
        if (head->next)
            printf(" -> ");
        head = head->next;
    }
    printf("\n");
}

void rotate_node(t_node **address)
{
    t_node  *first;
    t_node  *tmp;

    if (!address || !*address || !(*address)->next)
        return ;
    first = *address;
    *address = first->next;
    first->next = NULL;
    tmp = *address;
    while (tmp->next)
        tmp = tmp->next;
    tmp->next = first;
}

int is_in_list(t_node *head, int id)
{
    while (head)
    {
        if (head->id == id)
            return (1);
        head = head->next;
    }
    return (0);
}

void move_nth_to_last(t_node **address, int n)
{
    t_node  *prev;
    t_node  *target;
    t_node  *last;
    int     i;

    if (!address || !*address || !(*address)->next || n < 0)
        return ;
    prev = NULL;
    target = *address;
    i = 0;
    while (target && i < n)
    {
        prev = target;
        target = target->next;
        i++;
    }
    if (!target || !target->next)
        return ;
    if (prev)
        prev->next = target->next;
    else
        *address = target->next;
    target->next = NULL;
    last = *address;
    while (last->next)
        last = last->next;
    last->next = target;
}

t_node  *pop_n(t_node **address, int n)
{
    t_node  *prev;
    t_node  *target;
    int     i;

    if (!address || !*address || n < 0)
        return (NULL);
    prev = NULL;
    target = *address;
    i = 0;
    while (target && i < n)
    {
        prev = target;
        target = target->next;
        i++;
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


void free_node(t_node **address)
{
    t_node  *tmp;
    t_node  *node;

    node = *address;
    while(node)
    {
		tmp = node->next;
		free(node);
		node = NULL;
		node = tmp;
    }
}


int len_node(t_node *node)
{
	int i;

	i = 0;
    if (!node)
    {
        return  (0);
    }
	while(node)
	{
		node = node->next;
		i++;
	}
	return (i);	
}

// int main(void)
// {
//     t_node  *list;

//     list = NULL;
//     append_node(&list, new_node(1));
//     append_node(&list, new_node(2));
//     append_node(&list, new_node(3));
//     append_node(&list, new_node(4));
//     append_node(&list, new_node(5));
//     append_node(&list, new_node(6));

// 	// rotate_node(&list);
// 	// move_nth_to_last(&list, 5);
// 	print_node(list);
// 	printf("len = %d\n", len_queue(list));
//     return (0);
// }

