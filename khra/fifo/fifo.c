#include "fifo.h"

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

struct fifo *fifo_init(void)
{
    struct fifo *fifo = malloc(sizeof(struct fifo));
    if (!fifo)
        return NULL;
    fifo->head = NULL;
    fifo->tail = NULL;
    fifo->size = 0;
    return fifo;
}
size_t fifo_size(struct fifo *fifo)
{
    return fifo->size;
}

void fifo_push(struct fifo *fifo, int elt)
{
    struct list *new_node = malloc(sizeof(struct list));
    if (!new_node)
        return;
    new_node->data = elt;
    new_node->next = NULL;
    if (fifo->tail)
    {
        fifo->tail->next = new_node;
    }
    else
    {
        fifo->head = new_node;
    }
    fifo->tail = new_node;
    fifo->size++;
}

int fifo_head(struct fifo *fifo)
{
    return fifo->head->data;
}

void fifo_pop(struct fifo *fifo)
{
    if (fifo->size == 0)
        return;
    struct list *tmp = fifo->head;
    fifo->head = fifo->head->next;
    if (fifo->head == NULL)
    {
        fifo->tail = NULL;
    }
    free(tmp);
    fifo->size--;
}

void fifo_clear(struct fifo *fifo)
{
    while (fifo->size > 0)
    {
        fifo_pop(fifo);
    }
}

void fifo_destroy(struct fifo *fifo)
{
    fifo_clear(fifo);
    free(fifo);
}

void fifo_print(const struct fifo *fifo)
{
    struct list *current = fifo->head;
    while (current)
    {
        printf("%d\n", current->data);
        current = current->next;
    }
}
