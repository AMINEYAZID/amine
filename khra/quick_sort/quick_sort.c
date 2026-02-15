#include <stddef.h>

static void swap(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

static size_t partition(int *tab, size_t len)
{
    int pivot = tab[len - 1];
    size_t i = 0;

    for (size_t j = 0; j < len - 1; j++)
    {
        if (tab[j] <= pivot)
        {
            swap(&tab[i], &tab[j]);
            i++;
        }
    }
    swap(&tab[i], &tab[len - 1]);
    return i;
}

void quicksort(int *tab, size_t len)
{
    if (tab == NULL || len <= 1)
        return;

    size_t pivot_index = partition(tab, len);

    quicksort(tab, pivot_index);
    quicksort(tab + pivot_index + 1, len - pivot_index - 1);
}
