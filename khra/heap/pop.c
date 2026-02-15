#include <assert.h>
#include <stdlib.h>

#include "heap.h"

static void heapify_down(struct heap *heap, size_t index)
{
    while (index < heap->size)
    {
        size_t left = 2 * index + 1;
        size_t right = 2 * index + 2;
        size_t largest = index;

        if (left < heap->size && heap->array[left] > heap->array[largest])
            largest = left;

        if (right < heap->size && heap->array[right] > heap->array[largest])
            largest = right;

        if (largest == index)
            break;

        int temp = heap->array[index];
        heap->array[index] = heap->array[largest];
        heap->array[largest] = temp;

        index = largest;
    }
}

int pop(struct heap *heap)
{
    assert(heap && heap->size > 0);

    int root = heap->array[0];
    heap->size--;

    if (heap->size > 0)
    {
        heap->array[0] = heap->array[heap->size];
        heapify_down(heap, 0);
    }

    if (heap->size < heap->capacity / 2 && heap->capacity > 8)
    {
        size_t new_capacity = heap->capacity / 2;
        if (new_capacity < 8)
            new_capacity = 8;

        int *new_array = realloc(heap->array, sizeof(int) * new_capacity);
        if (new_array)
        {
            heap->array = new_array;
            heap->capacity = new_capacity;
        }
    }

    return root;
}
