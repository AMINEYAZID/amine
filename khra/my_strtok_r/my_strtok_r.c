#include "my_strtok_r.h"

#include <stddef.h>
#include <stdio.h>

static int is_delim(char c, const char *delim)
{
    for (const char *d = delim; *d != '\0'; d++)
    {
        if (c == *d)
        {
            return 1;
        }
    }
    return 0;
}

char *my_strtok_r(char *str, const char *delim, char **saveptr)
{
    char *token_start;

    if (str == NULL)
    {
        str = *saveptr;
    }

    while (*str != '\0' && is_delim(*str, delim))
    {
        str++;
    }

    if (*str == '\0')
    {
        *saveptr = str;
        return NULL;
    }

    token_start = str;

    while (*str != '\0' && !is_delim(*str, delim))
    {
        str++;
    }

    if (*str != '\0')
    {
        *str = '\0';
        *saveptr = str + 1;
    }
    else
    {
        *saveptr = str;
    }

    return token_start;
}
