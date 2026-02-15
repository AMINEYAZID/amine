#include "element_count.h"

size_t element_count(int *begin, int *end)
{
    if (begin == NULL || end == NULL || begin > end)
    {
        return 0;
    }

    return (end - begin);
}
