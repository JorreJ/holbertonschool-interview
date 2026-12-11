#include "sort.h"

/**
 * sift_down - Restores the max heap property
 * @array: Array to sort
 * @size: Size of the array
 * @root: Index of the root node
 * @heap_size: Current size of the heap
 */
void sift_down(int *array, size_t size, size_t root, size_t heap_size)
{
    size_t largest = root;
    size_t left = 2 * root + 1;
    size_t right = 2 * root + 2;
    int temp;

    if (left < heap_size && array[left] > array[largest])
        largest = left;

    if (right < heap_size && array[right] > array[largest])
        largest = right;

    if (largest != root)
    {
        temp = array[root];
        array[root] = array[largest];
        array[largest] = temp;

        print_array(array, size);

        sift_down(array, size, largest, heap_size);
    }
}

/**
 * heap_sort - Sorts an array of integers using Heap sort
 * @array: Array to sort
 * @size: Size of the array
 */
void heap_sort(int *array, size_t size)
{
    size_t i;
    int temp;

    if (array == NULL || size < 2)
        return;

    /* Build the max heap */
    for (i = size / 2; i > 0; i--)
        sift_down(array, size, i - 1, size);

    /* Extract elements from the heap */
    for (i = size - 1; i > 0; i--)
    {
        temp = array[0];
        array[0] = array[i];
        array[i] = temp;

        print_array(array, size);

        sift_down(array, size, 0, i);
    }
}
