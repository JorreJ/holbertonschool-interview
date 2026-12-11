#!/usr/bin/python3
"""Module that calculates the amount of rainwater retained between walls."""


def rain(walls):
    """Calculate the total amount of rainwater retained between walls.

    Args:
        walls (list of int): List of non-negative integers representing the
            heights of walls with unit width 1.

    Returns:
        int: Integer indicating the total amount of rainwater retained.
    """
    if not walls:
        return 0

    left = 0
    right = len(walls) - 1

    left_max = 0
    right_max = 0
    water = 0

    while left < right:
        if walls[left] < walls[right]:
            if walls[left] >= left_max:
                left_max = walls[left]
            else:
                water += left_max - walls[left]
            left += 1
        else:
            if walls[right] >= right_max:
                right_max = walls[right]
            else:
                water += right_max - walls[right]
            right -= 1

    return water
