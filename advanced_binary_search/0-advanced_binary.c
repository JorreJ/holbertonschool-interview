#include "search_algos.h"

/**
 * print_array - Prints a subarray of integers
 * @array: Pointer to the first element of the array
 * @left: Starting index of the subarray
 * @right: Ending index of the subarray
 */
void print_array(int *array, size_t left, size_t right)
{
	size_t i;

	printf("Searching in array: ");
	for (i = left; i <= right; i++)
	{
		if (i > left)
			printf(", ");
		printf("%d", array[i]);
	}
	printf("\n");
}

/**
 * binary_recursive - Recursively searches for the first occurrence of a value
 * @array: Pointer to the first element of the array
 * @left: Starting index of the subarray
 * @right: Ending index of the subarray
 * @value: Value to search for
 *
 * Return: The index of the first occurrence, or -1 if not found
 */
int binary_recursive(int *array, size_t left, size_t right, int value)
{
	size_t mid;

	if (left > right)
		return (-1);

	print_array(array, left, right);

	mid = left + (right - left) / 2;

	/* Check if value is at the start or differs from the previous element */
	if (array[mid] == value && (mid == left || array[mid - 1] != value))
		return ((int)mid);

	/* Search left half, including mid, to find an earlier occurrence */
	if (array[mid] >= value)
		return (binary_recursive(array, left, mid, value));

	/* Otherwise, search strictly in the right half */
	return (binary_recursive(array, mid + 1, right, value));
}

/**
 * advanced_binary - Searches for a value in a sorted array of integers
 * @array: Pointer to the first element of the array
 * @size: Number of elements in the array
 * @value: Value to search for
 *
 * Return: The first index where value is located, or -1 if absent or NULL
 */
int advanced_binary(int *array, size_t size, int value)
{
	if (array == NULL || size == 0)
		return (-1);

	return (binary_recursive(array, 0, size - 1, value));
}
