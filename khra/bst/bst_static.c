#include "bst_static.h"

#include <stdlib.h>

static size_t calculate_required_capacity(size_t current_size)
{
    if (current_size == 0)
        return 1;
    return current_size * 2;
}

static int ensure_capacity(struct bst *tree, size_t required_index)
{
    if (tree == NULL)
        return 0;

    if (required_index >= tree->capacity)
    {
        size_t new_capacity = calculate_required_capacity(tree->capacity);
        struct value **new_data =
            realloc(tree->data, new_capacity * sizeof(struct value *));
        if (!new_data)
            return 0;

        for (size_t i = tree->capacity; i < new_capacity; i++)
        {
            new_data[i] = NULL;
        }

        tree->data = new_data;
        tree->capacity = new_capacity;
    }
    return 1;
}

struct bst *init(size_t capacity)
{
    struct bst *tree = malloc(sizeof(struct bst));
    if (!tree)
        return NULL;

    tree->capacity = (capacity > 0) ? capacity : 1;
    tree->size = 0;
    tree->data = calloc(tree->capacity, sizeof(struct value *));

    if (!tree->data)
    {
        free(tree);
        return NULL;
    }

    return tree;
}

void add(struct bst *tree, int value)
{
    if (tree == NULL)
        return;

    size_t current_index = 0;

    while (current_index < tree->capacity && tree->data[current_index] != NULL)
    {
        int current_value = tree->data[current_index]->val;

        if (value == current_value)
        {
            return;
        }
        else if (value < current_value)
        {
            current_index = 2 * current_index + 1;
        }
        else
        {
            current_index = 2 * current_index + 2;
        }

        if (!ensure_capacity(tree, current_index))
        {
            return;
        }
    }

    struct value *new_value = malloc(sizeof(struct value));
    if (!new_value)
        return;

    new_value->val = value;
    tree->data[current_index] = new_value;
    tree->size++;
}

int search(struct bst *tree, int value)
{
    if (tree == NULL || tree->size == 0)
        return -1;

    size_t current_index = 0;

    while (current_index < tree->capacity && tree->data[current_index] != NULL)
    {
        int current_value = tree->data[current_index]->val;

        if (value == current_value)
        {
            return current_index;
        }
        else if (value < current_value)
        {
            current_index = 2 * current_index + 1;
        }
        else
        {
            current_index = 2 * current_index + 2;
        }
    }

    return -1;
}

void bst_free(struct bst *tree)
{
    if (tree == NULL)
        return;

    if (tree->data != NULL)
    {
        for (size_t i = 0; i < tree->capacity; i++)
        {
            if (tree->data[i] != NULL)
            {
                free(tree->data[i]);
            }
        }
        free(tree->data);
    }

    free(tree);
}
