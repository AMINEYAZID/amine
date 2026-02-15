#include <stddef.h>

int my_round(float n)
{
    int rounded;
    if (n >= 0)
    {
        rounded = (n + 0.5f);
    }
    else
    {
        rounded = (n - 0.5f);
    }
    return rounded;
}
