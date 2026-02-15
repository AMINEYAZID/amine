#include <stddef.h>

char *my_strcpy(char *dest, const char *source)
{
    char *dest_start = dest;
    while ((*dest++ = *source++) != '\0')
        ;
    return dest_start;
}
