#include <stddef.h>

unsigned long fibo_iter(unsigned long n)
{
    if (n == 0)
        return 0;
    if (n == 1)
        return 1;

    unsigned long u0 = 0;
    unsigned long u1 = 1;
    unsigned long current;

    for (unsigned long i = 2; i <= n; i++)
    {
        current = u0 + u1;
        u0 = u1;
        u1 = current;
    }
    return current;
}
