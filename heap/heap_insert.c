/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap_insert.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gnadais- <gnadais-@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 18:57:20 by gnadais-          #+#    #+#             */
/*   Updated: 2026/12/16 18:57:20 by gnadais-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

static void	heapify_up(t_heap_node *node, t_compare cmp)
{
	while (node->parent && cmp(node->request, node->parent->request))
	{
		swap_node_requests(node->parent, node);
		node = node->parent;
	}
}

static void	place_node(t_heap_node *parent, t_heap_node *node)
{
	if (!parent->left)
		parent->left = node;
	else
		parent->right = node;
	node->parent = parent;
}

static int	insert_at_beginning(t_heap *heap, t_heap_node *node)
{
	if (heap->size == 0)
	{
		heap->head = node;
		heap->size++;
		return (1);
	}
	return (0);
}

/*
** The new node goes to index size + 1. The bits of that index, below the
** highest one, are the path from the root: 0 = left, 1 = right.
*/
int	heap_insert(t_heap *heap, t_request r)
{
	t_heap_node	*node;
	t_heap_node	*curr;
	int			mask;

	node = new_node(r);
	if (!node)
		return (0);
	if (insert_at_beginning(heap, node))
		return (1);
	curr = heap->head;
	mask = get_mask(heap->size + 1);
	while (mask > 1)
	{
		if (mask & (heap->size + 1))
			curr = curr->right;
		else
			curr = curr->left;
		mask >>= 1;
	}
	place_node(curr, node);
	heapify_up(node, heap->compare);
	heap->size++;
	return (1);
}
