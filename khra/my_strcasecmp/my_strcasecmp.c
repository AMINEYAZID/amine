#include <stddef.h>

static int my_tolower(int c)
{
    if (c >= 'A' && c <= 'Z')
        return c + ('a' - 'A');
    return c;
}

int my_strcasecmp(const char *s1, const char *s2)
{
    const char *p1 = s1;
    const char *p2 = s2;
    int c1;
    int c2;

    do
    {
        c1 = my_tolower(*p1);
        c2 = my_tolower(*p2);
        p1++;
        p2++;

        if (c1 == '\0')
            break;
    } while (c1 == c2);

    return c1 - c2;
}
