#!/usr/bin/python3
"""Module that calculates the perimeter of an island described in a grid."""


def island_perimeter(grid):
    """Calculate the perimeter of the island described in grid.

    Args:
        grid (list of list of int): A 2D grid of integers where 0 represents
            water and 1 represents land.

    Returns:
        int: The total perimeter of the island.
    """
    perimeter = 0

    for i in range(len(grid)):
        for j in range(len(grid[i])):
            if grid[i][j] == 1:
                perimeter += 4

                # Vérifier la cellule du haut
                if i > 0 and grid[i - 1][j] == 1:
                    perimeter -= 1

                # Vérifier la cellule du bas
                if i < len(grid) - 1 and grid[i + 1][j] == 1:
                    perimeter -= 1

                # Vérifier la cellule de gauche
                if j > 0 and grid[i][j - 1] == 1:
                    perimeter -= 1

                # Vérifier la cellule de droite
                if j < len(grid[i]) - 1 and grid[i][j + 1] == 1:
                    perimeter -= 1

    return perimeter
