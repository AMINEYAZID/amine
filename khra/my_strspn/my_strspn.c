#include "my_strspn.h"

#include <stddef.h>

size_t my_strspn(const char *s, const char *accept)
{
    size_t count = 0;

    for (int i = 0; s[i] != '\0'; i++)
    {
        int found = 0;

        for (int j = 0; accept[j] != '\0'; j++)
        {
            if (s[i] == accept[j])
            {
                found = 1;
                break;
            }
        }

        if (!found)
        {
            return count;
        }

        count++;
    }

    return count;
}
