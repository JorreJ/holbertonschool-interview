#include "sort.h"
#include <stdlib.h>
#include <stdio.h>

/**
 * radix_sort - Sorts an array of integers using LSD radix sort
 *
 * @array: Array of integers
 * @size: Number of elements in the array
 */
void radix_sort(int *array, size_t size)
{
	int *output;
	int max = 0;
	int exp = 1;
	int count[10];
	size_t i;
	int digit;

	if (array == NULL || size < 2)
		return;

	output = malloc(sizeof(int) * size);
	if (output == NULL)
		return;

	for (i = 0; i < size; i++)
	{
		if (array[i] > max)
			max = array[i];
	}

	while (max / exp > 0)
	{
		for (i = 0; i < 10; i++)
			count[i] = 0;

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

		print_array(array, size);

		if (exp > max / 10)
			break;

		exp *= 10;
	}

	free(output);
}
