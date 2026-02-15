
#include "is_set.h"

unsigned int is_set(unsigned int value, unsigned char n)
{
    unsigned int mask = 1u << (n - 1);

    return (value & mask) ? 1 : 0;
}
