#include <stddef.h>
unsigned char rol(unsigned char value, unsigned char roll)
{
    size_t size = sizeof(unsigned char) * 8;
    roll = roll % (sizeof(unsigned char) * 8);
    unsigned char left = value << roll;
    unsigned char right = value >> (size - roll);
    unsigned char res = left | right;
    return res;
}
