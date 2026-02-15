#include "dlist.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

struct dlist *dlist_init(void)
{
    struct dlist *list = malloc(sizeof(struct dlist));

    if (!list)
    {
        return NULL;
    }

    list->size = 0;
    list->head = NULL;
    list->tail = NULL;
    return list;
}

int dlist_push_front(struct dlist *list, int element)
{
    if (element < 0)
    {
        return 0;
    }

    struct dlist_item *new_item = malloc(sizeof(struct dlist_item));

    if (!new_item)
    {
        return 0;
    }

    new_item->data = element;
    new_item->prev = NULL;
    new_item->next = list->head;

    if (list->head)
    {
        list->head->prev = new_item;
    }
    else
    {
        list->tail = new_item;
    }

    list->head = new_item;
    list->size++;
    return 1;
}

void dlist_print(const struct dlist *list)
{
    const struct dlist_item *current = list->head;

    while (current)
    {
        printf("%d\n", current->data);
        current = current->next;
    }
}

int dlist_push_back(struct dlist *list, int element)
{
    if (element < 0)
    {
        return 0;
    }

    struct dlist_item *new_item = malloc(sizeof(struct dlist_item));

    if (!new_item)
    {
        return 0;
    }

    new_item->data = element;
    new_item->next = NULL;
    new_item->prev = list->tail;

    if (list->tail)
    {
        list->tail->next = new_item;
    }
    else
    {
        list->head = new_item;
    }

    list->tail = new_item;
    list->size++;
    return 1;
}

size_t dlist_size(const struct dlist *list)
{
    return list->size;
}

struct dlist_item *get_item_at_index(const struct dlist *list, size_t index)
{
    if (index >= list->size)
    {
        return NULL;
    }

    struct dlist_item *current;

    if (index < list->size / 2)
    {
        current = list->head;

        for (size_t i = 0; i < index; i++)
        {
            current = current->next;
        }
    }
    else
    {
        current = list->tail;

        for (size_t i = list->size - 1; i > index; i--)
        {
            current = current->prev;
        }
    }

    return current;
}

int dlist_get(const struct dlist *list, size_t index)
{
    struct dlist_item *item = get_item_at_index(list, index);

    if (!item)
    {
        return -1;
    }

    return item->data;
}

static int insert_at_middle(struct dlist *list, int element, size_t index)
{
    struct dlist_item *new_item = malloc(sizeof(struct dlist_item));

    if (!new_item)
    {
        return 0;
    }

    new_item->data = element;

    struct dlist_item *current = get_item_at_index(list, index);

    if (!current)
    {
        free(new_item);
        return 0;
    }

    new_item->prev = current->prev;
    new_item->next = current;
    current->prev->next = new_item;
    current->prev = new_item;

    list->size++;
    return 1;
}

int dlist_insert_at(struct dlist *list, int element, size_t index)
{
    if (element < 0 || index > list->size)
    {
        return 0;
    }

    if (index == 0)
    {
        return dlist_push_front(list, element);
    }

    if (index == list->size)
    {
        return dlist_push_back(list, element);
    }

    return insert_at_middle(list, element, index);
}

int dlist_find(const struct dlist *list, int element)
{
    if (element < 0)
    {
        return -1;
    }

    struct dlist_item *current = list->head;
    size_t index = 0;

    while (current)
    {
        if (current->data == element)
        {
            return index;
        }

        current = current->next;
        index++;
    }

    return -1;
}

static int remove_first_item(struct dlist *list)
{
    struct dlist_item *to_remove = list->head;
    int data = to_remove->data;

    list->head = to_remove->next;

    if (list->head)
    {
        list->head->prev = NULL;
    }
    else
    {
        list->tail = NULL;
    }

    free(to_remove);
    list->size--;
    return data;
}

static int remove_last_item(struct dlist *list)
{
    struct dlist_item *to_remove = list->tail;
    int data = to_remove->data;

    list->tail = to_remove->prev;
    list->tail->next = NULL;

    free(to_remove);
    list->size--;
    return data;
}

static int remove_middle_item(struct dlist *list, size_t index)
{
    struct dlist_item *to_remove = get_item_at_index(list, index);

    if (!to_remove)
    {
        return -1;
    }

    int data = to_remove->data;
    to_remove->prev->next = to_remove->next;
    to_remove->next->prev = to_remove->prev;

    free(to_remove);
    list->size--;
    return data;
}

int dlist_remove_at(struct dlist *list, size_t index)
{
    if (index >= list->size)
    {
        return -1;
    }

    if (index == 0)
    {
        return remove_first_item(list);
    }
    else if (index == list->size - 1)
    {
        return remove_last_item(list);
    }
    else
    {
        return remove_middle_item(list, index);
    }
}

void dlist_clear(struct dlist *list)
{
    struct dlist_item *current = list->head;

    while (current)
    {
        struct dlist_item *next = current->next;
        free(current);
        current = next;
    }

    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
}
