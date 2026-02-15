#include "str_revert.h"

#include <stddef.h>
void str_revert(char str[])
{
    if (str[0] == '\0')
    {
        return;
    }

    size_t len = 0;
    while (str[len] != '\0')
    {
        len++;
    }

    for (size_t i = 0; i < len / 2; i++)
    {
        char temp = str[i];
        str[i] = str[len - 1 - i];
        str[len - 1 - i] = temp;
    }
}
