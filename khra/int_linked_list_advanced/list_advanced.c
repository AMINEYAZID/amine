#include <stdio.h>
#include <stdlib.h>

#include "list.h"

struct list *list_insert(struct list *list, int value, size_t index)
{
    if (!list)
    {
        return list_append(list, value);
    }
    if (index == 0)
    {
        return list_prepend(list, value);
    }

    struct list *new_node = malloc(sizeof(struct list));
    if (!new_node)
        return NULL;
    new_node->data = value;

    struct list *current = list;
    for (size_t i = 0; i < index - 1 && current->next; i++)
    {
        current = current->next;
    }

    new_node->next = current->next;
    current->next = new_node;
    return list;
    free(list);
}

struct list *list_remove(struct list *list, size_t index)
{
    if (!list)
        return NULL;

    if (index == 0)
    {
        struct list *new_head = list->next;
        free(list);
        return new_head;
    }

    struct list *current = list;
    for (size_t i = 0; i < index - 1 && current->next; i++)
    {
        current = current->next;
    }

    if (!current->next)
        return list;

    struct list *to_remove = current->next;
    current->next = to_remove->next;
    free(to_remove);
    return list;
}

int list_find(struct list *list, int value)
{
    int index = 0;
    while (list)
    {
        if (list->data == value)
            return index;
        list = list->next;
        index++;
    }
    return -1;
}

struct list *list_concat(struct list *list1, struct list *list2)
{
    if (!list1)
        return list2;
    if (!list2)
        return list1;

    struct list *current = list1;
    while (current->next)
    {
        current = current->next;
    }
    current->next = list2;
    return list1;
}
