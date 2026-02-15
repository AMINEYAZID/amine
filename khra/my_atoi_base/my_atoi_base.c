#include <assert.h>
#include <stddef.h>

static int char_index(char c, const char *str)
{
    int i = 0;
    while (str[i])
    {
        if (str[i] == c)
            return i;
        i++;
    }
    return -1;
}

static int is_whitespace(char c)
{
    return (c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\f'
            || c == '\v');
}

int my_atoi_base(const char *str, const char *base)
{
    if (str[0] == '\0')
        return 0;

    int base_len = 0;
    while (base[base_len] != '\0')
    {
        base_len++;
    }

    int i = 0;
    while (is_whitespace(str[i]))
    {
        i++;
    }

    int sign = 1;
    if (str[i] == '+' || str[i] == '-')
    {
        if (str[i] == '-')
            sign = -1;
        i++;
    }

    if (str[i] == '\0')
        return 0;

    long result = 0;
    int digit_count = 0;

    while (str[i] != '\0')
    {
        int digit_value = char_index(str[i], base);

        if (digit_value == -1)
        {
            return 0;
        }
        long tmp = (((1UL << (sizeof(long) * 8 - 2)) - 1) / base_len);

        if (result > tmp)
        {
            return 0;
        }

        result = result * base_len + digit_value;
        digit_count++;
        i++;
    }

    if (digit_count == 0)
        return 0;

    return sign * result;
}
