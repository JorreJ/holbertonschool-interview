#include "lists.h"


/**
 * reverse_list - reverses a linked list
 *
 * @head: head of the list
 *
 * Return: new head of reversed list
 */
static listint_t *reverse_list(listint_t *head)
{
	listint_t *prev = NULL;
	listint_t *current;
	listint_t *next;

	current = head;

	while (current != NULL)
	{
		next = current->next;
		current->next = prev;
		prev = current;
		current = next;
	}

	return (prev);
}


/**
 * is_palindrome - checks if a linked list is a palindrome
 *
 * @head: pointer to pointer of first node
 *
 * Return: 1 if palindrome, 0 otherwise
 */
int is_palindrome(listint_t **head)
{
	listint_t *slow;
	listint_t *fast;
	listint_t *second_half;
	listint_t *first_half;

	if (head == NULL || *head == NULL || (*head)->next == NULL)
		return (1);

	slow = *head;
	fast = *head;

	/*
	 * Find middle of list
	 */
	while (fast->next != NULL && fast->next->next != NULL)
	{
		slow = slow->next;
		fast = fast->next->next;
	}

	/*
	 * Reverse second half
	 */
	second_half = reverse_list(slow->next);

	first_half = *head;

	/*
	 * Compare both halves
	 */
	while (second_half != NULL)
	{
		if (first_half->n != second_half->n)
			return (0);

		first_half = first_half->next;
		second_half = second_half->next;
	}

	return (1);
}
