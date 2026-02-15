#include "my_atoi.h"

int my_atoi(const char *str)
{
    int result = 0;
    int sign = 1;
    int has_digits = 0;
    int i = 0;

    while (str[i] == ' ' || str[i] == '\t' || str[i] == '\n' || str[i] == '\r'
           || str[i] == '\v' || str[i] == '\f')
    {
        i++;
    }

    if (str[i] == '+')
    {
        i++;
    }
    else if (str[i] == '-')
    {
        sign = -1;
        i++;
    }

    if (str[i] == '+' || str[i] == '-')
    {
        return 0;
    }

    while (str[i] >= '0' && str[i] <= '9')
    {
        has_digits = 1;
        result = result * 10 + (str[i] - '0');
        i++;
    }

    if (!has_digits)
    {
        return 0;
    }

    if (str[i] != '\0')
    {
        return 0;
    }

    return sign * result;
}
