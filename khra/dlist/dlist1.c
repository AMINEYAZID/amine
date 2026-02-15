#include "dlist.h"
#include <stdlib.h>
#include <stdio.h>
#include <assert.h>

void dlist_map_square(struct dlist *list)
{
    struct dlist_item *current = list->head;
    while (current)
    {
        current->data = current->data * current->data;
        current = current->next;
    }
}

void dlist_reverse(struct dlist *list)
{
    if (list->size <= 1)
        return;
    
    struct dlist_item *current = list->head;
    struct dlist_item *temp = NULL;
    
    while (current)
    {
        temp = current->prev;
        current->prev = current->next;
        current->next = temp;
        current = current->prev;
    }
    
    temp = list->head;
    list->head = list->tail;
    list->tail = temp;
}

static struct dlist *split_at_middle(struct dlist *list, size_t index)
{
    struct dlist *new_list = dlist_init();
    if (!new_list)
        return NULL;
    
    struct dlist_item *split_point = get_item_at_index(list, index);
    if (!split_point)
    {
        free(new_list);
        return NULL;
    }
    
    new_list->head = split_point;
    new_list->tail = list->tail;
    new_list->size = list->size - index;
    
    list->tail = split_point->prev;
    list->tail->next = NULL;
    split_point->prev = NULL;
    
    list->size = index;
    return new_list;
}

struct dlist *dlist_split_at(struct dlist *list, size_t index)
{
    if (index > list->size)
        return NULL;
    
    if (index == list->size)
        return dlist_init();
    
    if (index == 0)
    {
        struct dlist *new_list = dlist_init();
        if (!new_list)
            return NULL;
        
        new_list->head = list->head;
        new_list->tail = list->tail;
        new_list->size = list->size;
        
        list->head = NULL;
        list->tail = NULL;
        list->size = 0;
        return new_list;
    }
    
    return split_at_middle(list, index);
}

void dlist_concat(struct dlist *list1, struct dlist *list2)
{
    if (list2->size == 0)
        return;
    
    if (list1->size == 0)
    {
        list1->head = list2->head;
        list1->tail = list2->tail;
    }
    else
    {
        list1->tail->next = list2->head;
        list2->head->prev = list1->tail;
        list1->tail = list2->tail;
    }
    
    list1->size += list2->size;
    
    list2->head = NULL;
    list2->tail = NULL;
    list2->size = 0;
}

static unsigned int min_three(unsigned int a, unsigned int b, unsigned int c)
{
    return (a < b) ? ((a < c) ? a : c) : ((b < c) ? b : c);
}

unsigned int dlist_levenshtein(const struct dlist *list1, const struct dlist *list2)
{
    size_t len1 = list1->size;
    size_t len2 = list2->size;
    
    if (len1 == 0) return len2;
    if (len2 == 0) return len1;
    
    unsigned int **matrix = malloc((len1 + 1) * sizeof(unsigned int *));
    for (size_t i = 0; i <= len1; i++)
        matrix[i] = malloc((len2 + 1) * sizeof(unsigned int));
    
    for (size_t i = 0; i <= len1; i++)
        matrix[i][0] = i;
    for (size_t j = 0; j <= len2; j++)
        matrix[0][j] = j;
    
    for (size_t i = 1; i <= len1; i++)
    {
        for (size_t j = 1; j <= len2; j++)
        {
            int cost = (dlist_get(list1, i - 1) == dlist_get(list2, j - 1)) ? 0 : 1;
            unsigned int deletion = matrix[i-1][j] + 1;
            unsigned int insertion = matrix[i][j-1] + 1;
            unsigned int substitution = matrix[i-1][j-1] + cost;
            
            matrix[i][j] = min_three(deletion, insertion, substitution);
        }
    }
    
    unsigned int result = matrix[len1][len2];
    
    for (size_t i = 0; i <= len1; i++)
        free(matrix[i]);
    free(matrix);
    
    return result;
}
