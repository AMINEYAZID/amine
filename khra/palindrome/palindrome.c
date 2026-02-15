
#include <stddef.h>

static int is_alphanumeric(char c)
{
    return (c >= '0' && c <= '9') || (c >= 'A' && c <= 'Z')
        || (c >= 'a' && c <= 'z');
}

int palindrome(const char *s)
{
    if (s == NULL)
    {
        return 0;
    }

    const char *start = s;
    const char *end = s;

    while (*end != '\0')
    {
        end++;
    }
    if (end > start)
    {
        end--;
    }

    while (start < end)
    {
        while (start < end && !is_alphanumeric(*start))
        {
            start++;
        }

        while (start < end && !is_alphanumeric(*end))
        {
            end--;
        }
        if (start < end && *start != *end)
        {
            return 0;
        }

        start++;
        end--;
    }

    return 1;
}
