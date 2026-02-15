#include "my_itoa.h"

#include <stddef.h>

char *my_itoa(int value, char *s)
{
    char *ptr = s;
    char *start = s;
    char temp;
    int is_negative = 0;

    if (value == 0)
    {
        s[0] = '0';
        s[1] = '\0';
        return s;
    }

    if (value < 0)
    {
        is_negative = 1;
        value = -value;
    }
    while (value != 0)
    {
        *ptr++ = '0' + (value % 10);
        value /= 10;
    }

    if (is_negative)
    {
        *ptr++ = '-';
    }

    *ptr = '\0';

    ptr--;
    while (start < ptr)
    {
        temp = *start;
        *start = *ptr;
        *ptr = temp;
        start++;
        ptr--;
    }

    return s;
}
