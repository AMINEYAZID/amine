#include <assert.h>
#include <stdlib.h>

#include "heap.h"

static void heapify_up(struct heap *heap, size_t index)
{
    while (index > 0)
    {
        size_t parent = (index - 1) / 2;
        if (heap->array[parent] >= heap->array[index])
            break;

        int temp = heap->array[parent];
        heap->array[parent] = heap->array[index];
        heap->array[index] = temp;

        index = parent;
    }
}

void add(struct heap *heap, int val)
{
    assert(heap);

    if (heap->size == heap->capacity)
    {
        size_t new_capacity = heap->capacity * 2;
        int *new_array = realloc(heap->array, sizeof(int) * new_capacity);
        if (!new_array)
            return;

        heap->array = new_array;
        heap->capacity = new_capacity;
    }

    heap->array[heap->size] = val;
    heapify_up(heap, heap->size);
    heap->size++;
}
