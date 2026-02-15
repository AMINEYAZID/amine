
#include "my_memmove.h"
void *my_memmove(void *dest, const void *src, size_t n)
{
    char *d = dest;
    const char *s = src;

    if (d == s || n == 0)
    {
        return dest;
    }

    if (d > s && d < s + n)
    {
        for (size_t i = n; i > 0; i--)
        {
            d[i - 1] = s[i - 1];
        }
    }
    else
    {
        for (size_t i = 0; i < n; i++)
        {
            d[i] = s[i];
        }
    }

    return dest;
}
