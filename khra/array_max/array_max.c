#include <limits.h>
#include <stddef.h>

int array_max(const int array[], size_t size)
{
    if (size == 0 )
    {
        return INT_MIN;
    }
    int maximum = INT_MIN;
    for (size_t i = 0; i < size; i++)
    {
        if (maximum < array[i])
        {
            maximum = array[i];
        }
    }
    return maximum;
}
