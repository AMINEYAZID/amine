#include "int_vector_hill.h"

#include <stddef.h>

int int_vector_hill(struct int_vector vec)
{
    if (vec.size == 0)
        return -1;

    for (size_t i = 0; i < vec.size; i++)
    {
        if (vec.data[i] < 0)
            return -1;
    }

    if (vec.size == 1)
        return 0;

    size_t i = 0;
    while (i < vec.size - 1 && vec.data[i] < vec.data[i + 1])
    {
        i++;
    }

    size_t peak_start = i;

    while (i < vec.size - 1 && vec.data[i] == vec.data[i + 1])
    {
        i++;
    }

    for (size_t j = i; j < vec.size - 1; j++)
    {
        if (vec.data[j] < vec.data[j + 1])
            return -1;
    }

    return peak_start;
}
