#!/usr/bin/python3
"""Module that generates Pascal's triangle."""


def pascal_triangle(n):
    """Return a list of lists representing Pascal's triangle of size n.

    Args:
        n (int): Number of rows of Pascal's triangle to generate.

    Returns:
        list of list of int: List of lists of integers representing Pascal's
        triangle, or an empty list if n is less than or equal to 0.
    """
    triangle = []

    if n <= 0:
        return triangle

    for i in range(n):
        row = [1] * (i + 1)

        for j in range(1, i):
            row[j] = triangle[i - 1][j - 1] + triangle[i - 1][j]

        triangle.append(row)

    return triangle
