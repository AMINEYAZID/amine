#include "simple_fnmatch.h"

#include <stddef.h>
int simple_fnmatch(const char *p, const char *s)
{
    const char *star_p = NULL;
    const char *star_s = NULL;

    while (*s != '\0')
    {
        if (*p == '\\')
        {
            if (*++p == '\0' || *p != *s)
                return FNM_NOMATCH;
            p++;
            s++;
        }
        else if (*p == '?')
        {
            p++;
            s++;
        }
        else if (*p == '*')
        {
            star_p = p++;
            star_s = s;
        }
        else
        {
            if (*p == *s)
            {
                p++;
                s++;
            }
            else if (star_p != NULL)
            {
                p = star_p + 1;
                s = ++star_s;
            }
            else
                return FNM_NOMATCH;
        }
    }

    while (*p == '*')
        p++;
    return (*p == '\0') ? 0 : FNM_NOMATCH;
}
