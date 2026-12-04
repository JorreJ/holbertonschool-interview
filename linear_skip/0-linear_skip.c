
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
    skiplist_t *current, *previous;

    if (head == NULL)
        return (NULL);

    current = head;
    previous = head;

    while (current->express != NULL && current->n < value)
    {
        printf("Value checked at index [%lu] = [%d]\n",
               current->express->index, current->express->n);

        previous = current;
        current = current->express;
    }

    if (current->n < value && current->express == NULL)
    {
        printf("Value checked at index [%lu] = [%d]\n",
               current->index, current->n);
    }

    if (current->express == NULL && current->n < value)
    {
        printf("Value found between indexes [%lu] and [%lu]\n",
               current->index, current->next->next->index);
    }
    else
    {
        printf("Value found between indexes [%lu] and [%lu]\n",
               previous->index, current->index);
    }

    previous = current;

    while (previous != NULL)
    {
        printf("Value checked at index [%lu] = [%d]\n",
               previous->index, previous->n);

        if (previous->n == value)
            return (previous);

        if (previous->n > value)
            return (NULL);

        previous = previous->next;
    }

    return (NULL);
}
