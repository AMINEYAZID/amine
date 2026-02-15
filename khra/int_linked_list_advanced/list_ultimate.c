
#include <stdio.h>
#include <stdlib.h>

#include "list.h"

static struct list *merge(struct list *left, struct list *right)
{
    if (!left)
        return right;
    if (!right)
        return left;

    struct list *result = NULL;

    if (left->data <= right->data)
    {
        result = left;
        result->next = merge(left->next, right);
    }
    else
    {
        result = right;
        result->next = merge(left, right->next);
    }
    return result;
}

static void split(struct list *source, struct list **front, struct list **back)
{
    if (!source || !source->next)
    {
        *front = source;
        *back = NULL;
        return;
    }

    struct list *slow = source;
    struct list *fast = source->next;

    while (fast)
    {
        fast = fast->next;
        if (fast)
        {
            slow = slow->next;
            fast = fast->next;
        }
    }

    *front = source;
    *back = slow->next;
    slow->next = NULL;
}

static struct list *merge_sort(struct list *list)
{
    if (!list || !list->next)
        return list;

    struct list *front = NULL;
    struct list *back = NULL;

    split(list, &front, &back);

    front = merge_sort(front);
    back = merge_sort(back);

    return merge(front, back);
}

struct list *list_sort(struct list *list)
{
    return merge_sort(list);
}

struct list *list_reverse(struct list *list)
{
    struct list *prev = NULL;
    struct list *current = list;
    struct list *next = NULL;

    while (current)
    {
        next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    }

    return prev;
}

struct list *list_split(struct list *list, size_t index)
{
    if (!list)
        return NULL;

    /*if (index == 0)
    {
        struct list *second_part = list;

        return second_part;
    }*/

    struct list *current = list;
    for (size_t i = 0; i < index && current->next; i++)
    {
        current = current->next;
    }

    if (!current->next)
        return NULL;

    struct list *second_part = current->next;
    current->next = NULL;
    return second_part;
}
