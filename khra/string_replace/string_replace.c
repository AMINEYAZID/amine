#include <assert.h>
#include <stddef.h>
#include <stdlib.h>

static size_t count_occurrences(char c, const char *str)
{
    size_t count = 0;
    const char *ptr = str;

    while (*ptr)
    {
        if (*ptr == c)
            count++;
        ptr++;
    }
    return count;
}

static size_t calculate_new_length(const char *str, size_t occurrences,
                                   const char *pattern)
{
    size_t pattern_len = 0;
    size_t str_len = 0;

    while (str[str_len])
        str_len++;

    if (pattern)
        while (pattern[pattern_len])
            pattern_len++;

    return str_len + occurrences * (pattern_len - 1);
}

char *string_replace(char c, const char *str, const char *pattern)
{
    if (!str)
        return NULL;

    assert(c != '\0');

    size_t occurrences = count_occurrences(c, str);
    size_t new_len = calculate_new_length(str, occurrences, pattern);
    char *result = malloc(new_len + 1);

    if (!result)
        return NULL;

    char *dest = result;
    const char *src = str;

    while (*src)
    {
        if (*src == c)
        {
            if (pattern)
            {
                const char *pat = pattern;
                while (*pat)
                    *dest++ = *pat++;
            }
        }
        else
        {
            *dest++ = *src;
        }
        src++;
    }

    *dest = '\0';
    return result;
}
