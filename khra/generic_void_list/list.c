#include "list.h"

#include <assert.h>
#include <stdlib.h>
#include <string.h>

struct list *list_prepend(struct list *list, const void *value,
                          size_t data_size)
{
    struct list *new_node = malloc(sizeof(struct list));
    if (!new_node)
        return NULL;

    new_node->data = malloc(data_size);
    if (!new_node->data)
    {
        free(new_node);
        return NULL;
    }

    memcpy(new_node->data, value, data_size);

    new_node->next = list;

    return new_node;
}

size_t list_length(struct list *list)
{
    size_t length = 0;
    struct list *current = list;

    while (current != NULL)
    {
        length++;
        current = current->next;
    }

    return length;
}

void list_destroy(struct list *list)
{
    struct list *current = list;
    struct list *next;

    while (current != NULL)
    {
        next = current->next;
        free(current->data);
        free(current);
        current = next;
    }
}
