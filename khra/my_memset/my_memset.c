#include "my_memset.h"

void *my_memset(void *s, int c, size_t n)
{
    unsigned char *ptr = s;
    unsigned char value = c;

    while (n-- > 0)
    {
        *ptr++ = value;
    }

    return s;
}
