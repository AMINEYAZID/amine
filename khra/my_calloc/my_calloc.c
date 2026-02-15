#include "my_calloc.h"

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

void *my_calloc(size_t n, size_t size)
{
    char *p = malloc(size * n);
    if (!p)
        return NULL;
    for (size_t i = 0; i < n * size; i++)
    {
        p[i] = 0;
    }
    return p;
    free(p);
}
