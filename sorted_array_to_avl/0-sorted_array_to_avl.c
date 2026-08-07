#include <stdlib.h>
#include "binary_trees.h"


/**
 * create_node - Creates a new tree node
 *
 * @value: Value stored in node
 *
 * Return: New node or NULL
 */
static avl_t *create_node(int value)
{
	avl_t *node;

	node = malloc(sizeof(avl_t));
	if (node == NULL)
		return (NULL);

	node->n = value;
	node->parent = NULL;
	node->left = NULL;
	node->right = NULL;

	return (node);
}


/**
 * build_tree - Recursively builds AVL tree
 *
 * @array: Sorted array
 * @start: Start index
 * @end: End index
 * @parent: Parent node
 *
 * Return: Root of subtree
 */
static avl_t *build_tree(int *array, int start, int end, avl_t *parent)
{
	avl_t *root;
	int mid;

	if (start > end)
		return (NULL);

	mid = (start + end) / 2;

	root = create_node(array[mid]);
	if (root == NULL)
		return (NULL);

	root->parent = parent;

	root->left = build_tree(array, start, mid - 1, root);

	root->right = build_tree(array, mid + 1, end, root);

	return (root);
}


/**
 * sorted_array_to_avl - Builds an AVL tree from sorted array
 *
 * @array: Sorted array
 * @size: Size of array
 *
 * Return: Root node or NULL
 */
avl_t *sorted_array_to_avl(int *array, size_t size)
{
	if (array == NULL || size == 0)
		return (NULL);

	return (build_tree(array, 0, size - 1, NULL));
}
