#include <stddef.h>
int int_sqrt(int n)
{
    if (n < 0)
        return -1;
    if (n == 0 || n == 1)
        return n;
    int result = 1;
    while (result <= n / result)
    {
        result++;
    }
    return result - 1;
}
