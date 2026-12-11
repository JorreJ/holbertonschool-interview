#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/**
 * is_digit - Checks if a string contains only digits
 * @str: String to check
 *
 * Return: 1 if valid, 0 otherwise
 */
int is_digit(char *str)
{
	int i;

	if (str == NULL || *str == '\0')
		return (0);

	for (i = 0; str[i] != '\0'; i++)
	{
		if (str[i] < '0' || str[i] > '9')
			return (0);
	}

	return (1);
}

/**
 * multiply - Multiplies two positive numbers represented as strings
 * @num1: First number
 * @num2: Second number
 *
 * Return: Result as a string
 */
char *multiply(char *num1, char *num2)
{
	int len1 = strlen(num1);
	int len2 = strlen(num2);
	int *result;
	int i, j, sum, carry;
	char *output;
	int k = 0;

	result = calloc(len1 + len2, sizeof(int));
	if (result == NULL)
		return (NULL);

	for (i = len1 - 1; i >= 0; i--)
	{
		for (j = len2 - 1; j >= 0; j--)
		{
			sum = (num1[i] - '0') * (num2[j] - '0');
			sum += result[i + j + 1];

			result[i + j + 1] = sum % 10;
			result[i + j] += sum / 10;
		}
	}

	output = malloc(len1 + len2 + 1);
	if (output == NULL)
	{
		free(result);
		return (NULL);
	}

	i = 0;
	while (i < len1 + len2 - 1 && result[i] == 0)
		i++;

	for (; i < len1 + len2; i++)
		output[k++] = result[i] + '0';

	output[k] = '\0';

	free(result);
	return (output);
}

/**
 * main - Entry point
 * @argc: Argument count
 * @argv: Argument vector
 *
 * Return: 0 on success, 98 on error
 */
int main(int argc, char **argv)
{
	char *result;

	if (argc != 3 || !is_digit(argv[1]) || !is_digit(argv[2]))
	{
		printf("Error\n");
		return (98);
	}

	result = multiply(argv[1], argv[2]);
	if (result == NULL)
	{
		printf("Error\n");
		return (98);
	}

	printf("%s\n", result);

	free(result);
	return (0);
}
