#include <stddef.h>
size_t array_min(const int arr[], size_t start, size_t size)
{
    size_t min_index = start;
    for (size_t i = start; i < size; i++)
    {
        if (arr[i] < arr[min_index])
        {
            min_index = i;
        }
    }
    return min_index;
}

void selection_sort(int arr[], size_t size)
{
    for (size_t i = 0; i < size; i++)
    {
        size_t min_index = array_min(arr, i, size);

        if (min_index != i)
        {
            int temp = arr[i];
            arr[i] = arr[min_index];
            arr[min_index] = temp;
        }
    }
}
