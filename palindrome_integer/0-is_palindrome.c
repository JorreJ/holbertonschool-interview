#include "palindrome.h"


/**
 * is_palindrome - Checks if an unsigned integer is a palindrome
 *
 * @n: Number to check
 *
 * Return: 1 if palindrome, 0 otherwise
 */
int is_palindrome(unsigned long n)
{
	unsigned long divisor;
	unsigned long first;
	unsigned long last;

	/* Single digit numbers are palindromes */
	if (n < 10)
		return (1);

	/*
	 * Find the highest power of 10
	 * Example:
	 * 12321 -> 10000
	 */
	divisor = 1;

	while (n / divisor >= 10)
		divisor *= 10;


	while (n != 0)
	{
		/* Get first and last digits */
		first = n / divisor;
		last = n % 10;

		if (first != last)
			return (0);

		/*
		 * Remove first digit
		 * Remove last digit
		 */
		n = (n % divisor) / 10;

		/*
		 * Adjust divisor:
		 * two digits removed
		 */
		divisor /= 100;
	}

	return (1);
}
