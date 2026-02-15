#include "null_terminated_arrays.h"

#include <stddef.h>
void reverse_matrix(const char ***matrix)
{
    if (matrix == NULL)
        return;

    const char ***start = matrix;
    const char ***end = matrix;

    while (*end != NULL)
    {
        end++;
    }
    end--;

    while (start < end)
    {
        const char **temp = *start;
        *start = *end;
        *end = temp;
        start++;
        end--;
    }

    for (const char ***arr = matrix; *arr != NULL; arr++)
    {
        const char **inner_start = *arr;
        const char **inner_end = *arr;

        while (*inner_end != NULL)
        {
            inner_end++;
        }
        inner_end--;
        while (inner_start < inner_end)
        {
            const char *temp = *inner_start;
            *inner_start = *inner_end;
            *inner_end = temp;
            inner_start++;
            inner_end--;
        }
    }
}
