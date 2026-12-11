#include <stdio.h>
#include "search_algos.h"

/**
 * print_array - Prints the array being searched
 * @array: Pointer to the first element
 * @size: Number of elements
 */
void print_array(int *array, size_t size)
{
	size_t i;

	printf("Searching in array: ");

	for (i = 0; i < size; i++)
	{
		printf("%d", array[i]);
		if (i < size - 1)
			printf(", ");
	}
	printf("\n");
}

/**
 * advanced_binary_recursive - Searches recursively for the first occurrence
 * @array: Pointer to the first element
 * @left: Starting index
 * @right: Ending index
 * @value: Value to search for
 *
 * Return: First index of value, or -1 if not found
 */
int advanced_binary_recursive(int *array, size_t left,
			      size_t right, int value)
{
	size_t mid;
	int result;

	if (left > right)
		return (-1);

	print_array(array + left, right - left + 1);

	mid = left + (right - left) / 2;

	if (array[mid] >= value)
	{
		if (mid == left)
			return (array[mid] == value ? (int)mid : -1);

		result = advanced_binary_recursive(array, left,
						   mid - 1, value);

		if (result != -1)
			return (result);

		if (array[mid] == value)
			return ((int)mid);
	}
	else
	{
		return (advanced_binary_recursive(array, mid + 1,
						  right, value));
	}

	return (-1);
}

/**
 * advanced_binary - Searches for the first occurrence of a value
 * @array: Pointer to the first element
 * @size: Number of elements
 * @value: Value to search for
 *
 * Return: First index of value, or -1 if not found
 */
int advanced_binary(int *array, size_t size, int value)
{
	if (array == NULL || size == 0)
		return (-1);

	return (advanced_binary_recursive(array, 0, size - 1, value));
}
