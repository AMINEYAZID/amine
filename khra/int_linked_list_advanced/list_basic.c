#include <stdio.h>
#include <stdlib.h>

#include "list.h"

struct list *list_prepend(struct list *list, int value)
{
    struct list *new_node = malloc(sizeof(struct list));
    if (!new_node)
        return NULL;

    new_node->data = value;
    new_node->next = list;
    return new_node;
}

size_t list_length(struct list *list)
{
    size_t length = 0;
    while (list)
    {
        length++;
        list = list->next;
    }
    return length;
}

void list_print(struct list *list)
{
    while (list)
    {
        printf("%d", list->data);
        if (list->next)
            printf(" ");
        list = list->next;
    }
    printf("\n");
}

void list_destroy(struct list *list)
{
    while (list)
    {
        struct list *temp = list;
        list = list->next;
        free(temp);
    }
}

struct list *list_append(struct list *list, int value)
{
    struct list *new_node = malloc(sizeof(struct list));
    if (!new_node)
        return NULL;

    new_node->data = value;
    new_node->next = NULL;

    if (!list)
        return new_node;

    struct list *current = list;
    while (current->next)
    {
        current = current->next;
    }
    current->next = new_node;
    return list;
}
