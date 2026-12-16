/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap_remove.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gnadais- <gnadais-@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 18:57:20 by gnadais-          #+#    #+#             */
/*   Updated: 2026/12/16 18:57:20 by gnadais-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

static t_heap_node	*find_node(t_heap_node *node, int coder_id)
{
	t_heap_node	*found;

	if (!node)
		return (NULL);
	if (node->request.coder_id == coder_id)
		return (node);
	found = find_node(node->left, coder_id);
	if (!found)
		found = find_node(node->right, coder_id);
	return (found);
}

/*
** Removes the request of coder_id, wherever it is in the heap.
** The request is moved up to the root (each ancestor on the way moves one
** level down, which keeps the heap order), then popped normally.
*/
int	heap_remove(t_heap *heap, int coder_id)
{
	t_heap_node	*node;

	node = find_node(heap->head, coder_id);
	if (!node)
		return (0);
	while (node->parent)
	{
		swap_node_requests(node, node->parent);
		node = node->parent;
	}
	heap_pop(heap);
	return (1);
}
