#!/usr/bin/python3
"""Module that determines the fewest coins needed to meet a given total."""


def makeChange(coins, total):
    """Determine the fewest number of coins needed to meet a given total.

    Args:
        coins (list of int): List of the values of the coins in possession.
        total (int): Target amount to meet.

    Returns:
        int: Fewest number of coins needed to meet total, or -1 if total
        cannot be met by any combination of coins.
    """
    if total <= 0:
        return 0

    dp = [float('inf')] * (total + 1)

    dp[0] = 0

    for amount in range(1, total + 1):
        for coin in coins:
            if coin <= amount:
                dp[amount] = min(dp[amount], dp[amount - coin] + 1)

    return dp[total] if dp[total] != float('inf') else -1
