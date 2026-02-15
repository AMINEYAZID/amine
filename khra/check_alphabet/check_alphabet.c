#include "check_alphabet.h"

#include <stdio.h>

int check_alphabet(const char *str, const char *alphabet)
{
    if (alphabet == NULL || *alphabet == '\0')
        return 1;
    if (*str == '\0')
        return 0;
    for (const char *a = alphabet; *a != '\0'; a++)
    {
        int found = 0;
        for (const char *s = str; *s != '\0'; s++)
        {
            if (*s == *a)
            {
                found = 1;
                break;
            }
        }
        if (!found)
            return 0;
    }
    return 1;
}
