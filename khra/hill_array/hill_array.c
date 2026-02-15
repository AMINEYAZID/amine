#include "hill_array.h"

#include <stddef.h>

int top_of_the_hill(int tab[], size_t len)
{
    if (len == 0)
        return -1;

    for (size_t i = 0; i < len; i++)
    {
        if (tab[i] < 0)
            return -1;
    }

    size_t peak_index = 0;
    for (size_t i = 1; i < len; i++)
    {
        if (tab[i] > tab[peak_index])
        {
            peak_index = i;
        }
    }

    for (size_t i = 0; i < peak_index; i++)
    {
        if (tab[i] > tab[i + 1])
        {
            return -1;
        }
    }

    for (size_t i = peak_index; i < len - 1; i++)
    {
        if (tab[i] < tab[i + 1])
        {
            return -1;
        }
    }

    return peak_index;
}
