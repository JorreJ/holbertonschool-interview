#include "binary_trees.h"
#include <stdlib.h>

/**
 * get_last_node - Finds the last node in level order
 *
 * @root: Pointer to the root node
 *
 * Return: Pointer to the last node
 */
static heap_t *get_last_node(heap_t *root)
{
	heap_t *queue[1024];
	heap_t *node;
	int front = 0, rear = 0;

	if (!root)
		return (NULL);

	queue[rear++] = root;

	while (front < rear)
	{
		node = queue[front++];

		if (node->left)
			queue[rear++] = node->left;

		if (node->right)
			queue[rear++] = node->right;
	}

	return (node);
}

/**
 * sift_down - Restores the Max Heap property
 *
 * @root: Pointer to the root node
 */
static void sift_down(heap_t *root)
{
	heap_t *largest;
	int tmp;

	if (!root)
		return;

	largest = root;

	if (root->left && root->left->n > largest->n)
		largest = root->left;

	if (root->right && root->right->n > largest->n)
		largest = root->right;

	if (largest != root)
	{
		tmp = root->n;
		root->n = largest->n;
		largest->n = tmp;
		sift_down(largest);
	}
}

/**
 * heap_extract - Extracts the root node of a Max Binary Heap
 *
 * @root: Double pointer to the root node
 *
 * Return: Value of the extracted root, or 0 on failure
 */
int heap_extract(heap_t **root)
{
	heap_t *last;
	heap_t *parent;
	int value;

	if (!root || !*root)
		return (0);

	value = (*root)->n;

	if (!(*root)->left && !(*root)->right)
	{
		free(*root);
		*root = NULL;
		return (value);
	}

	last = get_last_node(*root);
	parent = last->parent;

	if (parent->left == last)
		parent->left = NULL;
	else
		parent->right = NULL;

	last->parent = NULL;

	if (last != *root)
	{
		last->left = (*root)->left;
		last->right = (*root)->right;

		if (last->left)
			last->left->parent = last;

		if (last->right)
			last->right->parent = last;

		free(*root);
		*root = last;
	}

	sift_down(*root);

	return (value);
}
