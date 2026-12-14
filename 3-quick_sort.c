#include "sort.h"

/**
 * swap_ints - Swaps two integers in an array
 * @a: Pointer to the first integer
 * @b: Pointer to the second integer
 */
static void swap_ints(int *a, int *b)
{
	int tmp;

	tmp = *a;
	*a = *b;
	*b = tmp;
}

/**
 * lomuto_partition - Partitions a subarray using Lomuto scheme (last element pivot)
 * @array: Array of integers
 * @size: Total size of the array
 * @low: Starting index of the partition
 * @high: Ending index of the partition (pivot index)
 *
 * Return: Final index of the pivot
 */
static int lomuto_partition(int *array, size_t size, int low, int high)
{
	int pivot, i, j;

	pivot = array[high];
	i = low;

	for (j = low; j < high; j++)
	{
		if (array[j] < pivot)
		{
			if (i != j)
			{
				swap_ints(&array[i], &array[j]);
				print_array(array, size);
			}
			i++;
		}
	}

	if (array[i] != array[high])
	{
		swap_ints(&array[i], &array[high]);
		print_array(array, size);
	}

	return (i);
}

/**
 * lomuto_sort - Recursively sorts subarrays using Lomuto partition scheme
 * @array: Array of integers
 * @size: Total size of the array
 * @low: Starting index of the partition
 * @high: Ending index of the partition
 */
static void lomuto_sort(int *array, size_t size, int low, int high)
{
	int pivot_idx;

	if (low >= high)
		return;

	pivot_idx = lomuto_partition(array, size, low, high);
	lomuto_sort(array, size, low, pivot_idx - 1);
	lomuto_sort(array, size, pivot_idx + 1, high);
}

/**
 * quick_sort - Sorts an array of integers in ascending order
 *              using the Quick sort algorithm (Lomuto scheme)
 * @array: Pointer to the first element of the array
 * @size: Number of elements in the array
 */
void quick_sort(int *array, size_t size)
{
	if (!array || size < 2)
		return;

	lomuto_sort(array, size, 0, (int)size - 1);
}
