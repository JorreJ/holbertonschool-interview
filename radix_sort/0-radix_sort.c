#include "sort.h"
#include <stdlib.h>

/**
 * get_max - Finds the maximum value in an array of integers
 *
 * @array: Array of integers
 * @size: Number of elements in the array
 *
 * Return: The maximum integer found
 */
static int get_max(int *array, size_t size)
{
	int max = 0;
	size_t i;

	for (i = 0; i < size; i++)
	{
		if (array[i] > max)
			max = array[i];
	}
	return (max);
}

/**
 * counting_sort_radix - Sorts an array according to the digit represented by exp
 *
 * @array: Array of integers
 * @size: Number of elements in the array
 * @exp: Current digit exponent (1, 10, 100...)
 * @output: Temporary buffer array
 */
static void counting_sort_radix(int *array, size_t size, int exp, int *output)
{
	int count[10] = {0};
	size_t i;
	int digit;

	for (i = 0; i < size; i++)
	{
		digit = (array[i] / exp) % 10;
		count[digit]++;
	}
	for (i = 1; i < 10; i++)
		count[i] += count[i - 1];
	for (i = size; i > 0; i--)
	{
		digit = (array[i - 1] / exp) % 10;
		output[--count[digit]] = array[i - 1];
	}
	for (i = 0; i < size; i++)
		array[i] = output[i];
}

/**
 * radix_sort - Sorts an array of integers using LSD radix sort
 *
 * @array: Array of integers
 * @size: Number of elements in the array
 */
void radix_sort(int *array, size_t size)
{
	int *output;
	int max;
	int exp = 1;

	if (array == NULL || size < 2)
		return;
	output = malloc(sizeof(int) * size);
	if (output == NULL)
		return;
	max = get_max(array, size);
	while (max / exp > 0)
	{
		counting_sort_radix(array, size, exp, output);
		print_array(array, size);
		if (exp > max / 10)
			break;
		exp *= 10;
	}
	free(output);
}
