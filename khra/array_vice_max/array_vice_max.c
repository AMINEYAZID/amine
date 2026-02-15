#include "array_vice_max.h"

int array_vice_max(const int vec[], size_t size)
{
    if (size < 2)
        return -1;

    int max = vec[0];
    int vice_max = -1;

    for (size_t i = 1; i < size; i++)
    {
        if (vec[i] > max)
        {
            max = vec[i];
        }
    }

    for (size_t i = 0; i < size; i++)
    {
        if (vec[i] != max)
        {
            if (vice_max == -1 || vec[i] > vice_max)
            {
                vice_max = vec[i];
            }
        }
    }

    return vice_max;
}
