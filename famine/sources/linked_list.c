
#include "includes/famine.h"
#include <string.h>
#include <stdlib.h>

// --- t_ll ---

/*
 * @name   createEmptyNode
 * @brief  Create a new empty node
 * @return The newly create node
 */
t_ll	*createEmptyNode(void)
{
	t_ll	*node;

	node = calloc(1, sizeof(t_ll));
	if (!node)
		return (NULL);
	return (node);
}

/*
 * @name   createNode
 * @brief  Create a new node with a content on it
 * @param  data the content to put on the linked list
 * @return The newly created node
 */
t_ll	*createNode(void *data)
{
	t_ll	*node;

	node = calloc(1, sizeof(t_ll));
	if (!node)
		return (NULL);
	node->data = calloc(1, sizeof(*data));
	if (!node->data)
	{
		free(node);
		return (NULL);
	}
	node->data = memcpy(&node->data, data, sizeof(*data));
	return (node);
}


t_ll	*appendNodeBegin(t_ll **head, t_ll *node)
{
	node->next = *head;
	head = &node;

	return (*head);
}

t_ll	*appendNodeEnd(t_ll **head, t_ll *node)
{
	t_ll	*ptr = *head;

	while (ptr->next)
		ptr = ptr->next;
	ptr->next = node;
	return (*head);
}

/*
 * @name   destroyList
 * @brief  Will delete every node on the list, the content (void *data) of the
 *         node itself is not freed so it must be freed before detroying the list
 * @param  list a pointer to the head of the list
 */
void	destroyList(t_ll **list)
{
	while (list)
	{
		free(*list);
		*list = (*list)->next;
	}
	*list = NULL;
}
