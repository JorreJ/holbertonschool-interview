#include <stddef.h>
#include "binary_trees.h"

/**
 * tree_height - Measures the height of a binary tree
 * @tree: Pointer to the root node
 *
 * Return: Height of the tree
 */
static int tree_height(const binary_tree_t *tree)
{
    int left_height;
    int right_height;

    if (tree == NULL)
        return (0);

    left_height = tree_height(tree->left);
    right_height = tree_height(tree->right);

    if (left_height > right_height)
        return (left_height + 1);

    return (right_height + 1);
}

/**
 * check_bst - Checks if a tree is a valid BST
 * @tree: Pointer to the root node
 * @min: Minimum allowed value
 * @max: Maximum allowed value
 *
 * Return: 1 if valid BST, otherwise 0
 */
static int check_bst(const binary_tree_t *tree, long min, long max)
{
    if (tree == NULL)
        return (1);

    if (tree->n <= min || tree->n >= max)
        return (0);

    return (check_bst(tree->left, min, tree->n) &&
            check_bst(tree->right, tree->n, max));
}

/**
 * check_balance - Checks if a tree is balanced
 * @tree: Pointer to the root node
 *
 * Return: 1 if balanced, otherwise 0
 */
static int check_balance(const binary_tree_t *tree)
{
    int left_height;
    int right_height;
    int difference;

    if (tree == NULL)
        return (1);

    left_height = tree_height(tree->left);
    right_height = tree_height(tree->right);

    difference = left_height - right_height;

    if (difference < -1 || difference > 1)
        return (0);

    return (check_balance(tree->left) &&
            check_balance(tree->right));
}

/**
 * binary_tree_is_avl - Checks if a binary tree is a valid AVL tree
 * @tree: Pointer to the root node
 *
 * Return: 1 if valid AVL, otherwise 0
 */
int binary_tree_is_avl(const binary_tree_t *tree)
{
    if (tree == NULL)
        return (0);

    if (!check_bst(tree, -2147483649L, 2147483648L))
        return (0);

    if (!check_balance(tree))
        return (0);

    return (1);
}
