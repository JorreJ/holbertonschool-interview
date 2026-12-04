#include "regex.h"

/**
 * regex_match - Checks whether a string matches a pattern
 * @str: The string to scan
 * @pattern: The regular expression
 *
 * Return: 1 if the pattern matches, otherwise 0
 */
int regex_match(char const *str, char const *pattern)
{
    if (*pattern == '\0')
        return (*str == '\0');

    if (*(pattern + 1) == '*')
    {
        if (regex_match(str, pattern + 2))
            return (1);

        while (*str && (*pattern == '.' || *str == *pattern))
        {
            str++;

            if (regex_match(str, pattern + 2))
                return (1);
        }

        return (0);
    }

    if (*str && (*pattern == '.' || *str == *pattern))
        return (regex_match(str + 1, pattern + 1));

    return (0);
}
