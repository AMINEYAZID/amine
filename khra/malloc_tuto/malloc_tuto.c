#include "malloc_tuto.h"

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int *create_array(size_t size)
{
    return malloc(size * sizeof(int));
}

void free_array(int *arr)
{
    free(arr);
}

void read_and_inc(int *v)
{
    if (v)
        printf("%d", (*v)++);
}

char *my_strdup(const char *str)
{
    size_t len = 0;
    if (!str)
        return NULL;
    while (str != NULL && str[len] != 0)
    {
        len++;
    }

    char *tab = malloc(len + 1);
    if (!tab)
    {
        return NULL;
    }

    for (size_t i = 0; i < len; i++)
    {
        tab[i] = str[i];
    }
    tab[len] = 0;
    return tab;
}

char *my_strndup(const char *str, size_t n)
{
    if (!str)
        return NULL;
    size_t len = 0;
    while (str[len] != 0 && str != NULL)
    {
        len++;
    }
    char *copy = malloc(n + 1);
    if (copy)
    {
        memcpy(copy, str, n);
        copy[n] = '\0';
    }

    return copy;
}
