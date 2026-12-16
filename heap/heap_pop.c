/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap_pop.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gnadais- <gnadais-@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 18:57:20 by gnadais-          #+#    #+#             */
/*   Updated: 2026/12/16 18:57:20 by gnadais-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

static void	heapify_down(t_heap_node *node, t_compare cmp)
{
	t_heap_node	*child;

	while (node->left)
	{
		child = node->left;
		if (node->right && cmp(node->right->request, child->request))
			child = node->right;
		if (!cmp(child->request, node->request))
			return ;
		swap_node_requests(node, child);
		node = child;
	}
}

static t_heap_node	*get_last_node(t_heap *heap)
{
	t_heap_node	*curr;
	int			mask;

	mask = get_mask(heap->size);
	curr = heap->head;
	while (mask > 0)
	{
		if (mask & heap->size)
			curr = curr->right;
		else
			curr = curr->left;
		mask >>= 1;
	}
	return (curr);
}

static void	place_last_in_first(t_heap *heap)
{
	t_heap_node	*last;

	last = get_last_node(heap);
	if (last->parent->left == last)
		last->parent->left = NULL;
	else
		last->parent->right = NULL;
	last->parent = NULL;
	last->left = heap->head->left;
	last->right = heap->head->right;
	if (heap->size == 2)
		last->left = NULL;
	if (heap->size == 3)
		last->right = NULL;
	if (last->left)
		last->left->parent = last;
	if (last->right)
		last->right->parent = last;
	heap->head = last;
}

t_request	heap_pop(t_heap *heap)
{
	t_request	r;
	t_heap_node	*to_free;

	memset(&r, 0, sizeof(t_request));
	if (!heap->head)
		return (r);
	to_free = heap->head;
	r = to_free->request;
	if (heap->size == 1)
		heap->head = NULL;
	else
	{
		place_last_in_first(heap);
		heapify_down(heap->head, heap->compare);
	}
	free(to_free);
	heap->size--;
	return (r);
}
