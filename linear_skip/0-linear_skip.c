#include "search.h"

/**
 * linear_skip - Search for a value in a sorted skip list
 * @head: Pointer to the head of the skip list
 * @value: Value to search for
 *
 * Return: Pointer to the node containing value, or NULL
 */
skiplist_t *linear_skip(skiplist_t *head, int value)
{
	skiplist_t *current, *start;

	if (head == NULL)
		return (NULL);

	current = head;
	start = head;

	while (current->express != NULL && current->n < value)
	{
		start = current;
		current = current->express;
		printf("Value checked at index [%lu] = [%d]\n",
		       current->index, current->n);
	}

	if (current->n < value)
	{
		start = current;
		while (current->next != NULL)
			current = current->next;
	}

	printf("Value found between indexes [%lu] and [%lu]\n",
	       start->index, current->index);

	while (start != NULL && start->index <= current->index)
	{
		printf("Value checked at index [%lu] = [%d]\n",
		       start->index, start->n);

		if (start->n == value)
			return (start);

		if (start->n > value)
			return (NULL);

		start = start->next;
	}

	return (NULL);
}
