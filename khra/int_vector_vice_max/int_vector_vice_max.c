#include "int_vector_vice_max.h"

#include <stddef.h>

int int_vector_vice_max(const struct int_vector vec)
{
    int max = vec.data[0];
    int vice_max = vec.data[1];

    if (max < vice_max)
    {
        int temp = max;
        max = vice_max;
        vice_max = temp;
    }

    for (size_t i = 2; i < vec.size; i++)
    {
        if (vec.data[i] > max)
        {
            vice_max = max;
            max = vec.data[i];
        }
        else if (vec.data[i] > vice_max)
        {
            vice_max = vec.data[i];
        }
    }

    return vice_max;
}
