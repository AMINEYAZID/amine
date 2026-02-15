#include <stdlib.h>

#include "heap.h"

struct heap *create_heap(void)
{
    struct heap *h = malloc(sizeof(struct heap));
    if (!h)
        return NULL;

    h->size = 0;
    h->capacity = 8;
    h->array = malloc(sizeof(int) * h->capacity);

    if (!h->array)
    {
        free(h);
        return NULL;
    }

    return h;
}
