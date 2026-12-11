#include "search_algos.h"

/**
 * print_array - Affiche un sous-tableau d'entiers
 * @array: Pointeur vers le premier élément du tableau
 * @left: Index de début
 * @right: Index de fin
 */
void print_array(int *array, size_t left, size_t right)
{
	size_t i;

	printf("Searching in array: ");
	for (i = left; i <= right; i++)
	{
		if (i > left)
			printf(", ");
		printf("%d", array[i]);
	}
	printf("\n");
}

/**
 * binary_recursive - Recherche récursivement la première occurrence d'une valeur
 * @array: Pointeur vers le premier élément du tableau
 * @left: Index de début du sous-tableau
 * @right: Index de fin du sous-tableau
 * @value: Valeur à rechercher
 *
 * Return: L'index de la première occurrence, ou -1 si non trouvée
 */
int binary_recursive(int *array, size_t left, size_t right, int value)
{
	size_t mid;

	if (left > right)
		return (-1);

	print_array(array, left, right);

	mid = left + (right - left) / 2;

	/* Si on trouve la valeur ET qu'elle est soit au tout début, */
	/* soit différente de l'élément juste avant elle : c'est la 1ère occurrence */
	if (array[mid] == value && (mid == left || array[mid - 1] != value))
		return ((int)mid);

	/* Si la valeur est <= à l'élément du milieu, on continue à gauche */
	/* (y compris si array[mid] == value, pour trouver une occurrence plus tôt) */
	if (array[mid] >= value)
		return (binary_recursive(array, left, mid, value));

	/* Sinon, on cherche strictement à droite */
	return (binary_recursive(array, mid + 1, right, value));
}

/**
 * advanced_binary - Recherche une valeur dans un tableau trié d'entiers
 * @array: Pointeur vers le premier élément du tableau
 * @size: Nombre d'éléments dans le tableau
 * @value: Valeur à rechercher
 *
 * Return: Le premier index où se trouve value, ou -1 si absent / NULL
 */
int advanced_binary(int *array, size_t size, int value)
{
	if (array == NULL || size == 0)
		return (-1);

	return (binary_recursive(array, 0, size - 1, value));
}
