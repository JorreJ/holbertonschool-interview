#include "slide_line.h"

/**
 * slide_left - Slide and merge a line to the left
 *
 * @line: array of integers
 * @size: size of array
 *
 * Return: nothing
 */
static void slide_left(int *line, size_t size)
{
    size_t i, j = 0;
    int merged = 0;

    /* Move non-zero values to the left */
    for (i = 0; i < size; i++)
    {
        if (line[i] != 0)
        {
            line[j] = line[i];
            j++;
        }
    }

    /* Fill remaining positions with zeros */
    while (j < size)
    {
        line[j] = 0;
        j++;
    }

    /* Merge identical adjacent numbers */
    for (i = 0; i < size - 1; i++)
    {
        if (line[i] != 0 && line[i] == line[i + 1] && !merged)
        {
            line[i] *= 2;
            line[i + 1] = 0;
            merged = 1;
        }
        else
        {
            merged = 0;
        }
    }

    /* Compact again after merging */
    j = 0;
    for (i = 0; i < size; i++)
    {
        if (line[i] != 0)
        {
            line[j] = line[i];
            j++;
        }
    }

    while (j < size)
    {
        line[j] = 0;
        j++;
    }
}


/**
 * slide_line - Slide and merge a line in a direction
 *
 * @line: array of integers
 * @size: size of array
 * @direction: direction of slide
 *
 * Return: 1 on success, 0 on failure
 */
int slide_line(int *line, size_t size, int direction)
{
    size_t i;
    int temp;

    if (direction != SLIDE_LEFT && direction != SLIDE_RIGHT)
        return (0);

    if (direction == SLIDE_LEFT)
    {
        slide_left(line, size);
    }
    else
    {
        /* Reverse the array */
        for (i = 0; i < size / 2; i++)
        {
            temp = line[i];
            line[i] = line[size - i - 1];
            line[size - i - 1] = temp;
        }

        slide_left(line, size);

        /* Reverse back */
        for (i = 0; i < size / 2; i++)
        {
            temp = line[i];
            line[i] = line[size - i - 1];
            line[size - i - 1] = temp;
        }
    }

    return (1);
}
