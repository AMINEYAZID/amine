#include "vector.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct vector *vector_init(size_t n)
{
    struct vector *v = malloc(sizeof(struct vector));
    if (!v)
        return NULL;

    v->data = malloc(n * sizeof(int));
    if (!v->data)
    {
        free(v);
        return NULL;
    }

    v->size = 0;
    v->capacity = n;
    return v;
}

void vector_destroy(struct vector *v)
{
    if (v)
    {
        free(v->data);
        free(v);
    }
}

struct vector *vector_resize(struct vector *v, size_t n)
{
    if (!v || n == v->capacity)
        return v;

    int *new_data = realloc(v->data, n * sizeof(int));
    if (!new_data)
        return NULL;

    v->data = new_data;
    v->capacity = n;

    if (v->size > n)
        v->size = n;

    return v;
}

struct vector *vector_append(struct vector *v, int elt)
{
    if (!v)
        return NULL;

    if (v->size >= v->capacity)
    {
        struct vector *resized = vector_resize(v, v->capacity * 2);
        if (!resized)
            return NULL;
        v = resized;
    }

    v->data[v->size] = elt;
    v->size++;
    return v;
}

void vector_print(const struct vector *v)
{
    if (!v || v->size == 0)
    {
        putchar('\n');
        return;
    }

    for (size_t i = 0; i < v->size; i++)
    {
        printf("%d", v->data[i]);
        if (i < v->size - 1)
            printf(",");
    }
    putchar('\n');
}

struct vector *vector_insert(struct vector *v, size_t i, int elt)
{
    if (!v || i > v->size)
        return NULL;

    if (v->size >= v->capacity)
    {
        struct vector *resized = vector_resize(v, v->capacity * 2);
        if (!resized)
            return NULL;
        v = resized;
    }

    if (i < v->size)
    {
        memmove(&v->data[i + 1], &v->data[i], (v->size - i) * sizeof(int));
    }

    v->data[i] = elt;
    v->size++;
    return v;
}
struct vector *vector_reset(struct vector *v, size_t n)
{
    if (!v)
        return NULL;

    int *new_data = realloc(v->data, n * sizeof(int));
    if (!new_data)
        return NULL;

    v->data = new_data;
    v->size = 0;
    v->capacity = n;
    return v;
}
struct vector *vector_remove(struct vector *v, size_t i)
{
    if (!v || i >= v->size)
        return NULL;

    if (i < v->size - 1)
    {
        memmove(&v->data[i], &v->data[i + 1], (v->size - i - 1) * sizeof(int));
    }

    v->size--;

    if (v->size < v->capacity / 2)
    {
        struct vector *resized = vector_resize(v, v->capacity / 2);
        if (!resized)
            return NULL;
        v = resized;
    }

    return v;
}
