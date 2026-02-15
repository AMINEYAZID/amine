#include <assert.h>
#include <errno.h>
#include <stddef.h>
#include <stdio.h>

char *my_itoa_base(int n, char *s, const char *base)
{
    size_t base_len = 0;
    while (base[base_len] != '\0')
        base_len++;
    if (base_len < 2)
    {
        errno = EINVAL;
        return NULL;
    }

    if (n == 0)
    {
        s[0] = base[0];
        s[1] = '\0';
        return s;
    }

    int neg = (n < 0 && base_len == 10);

    unsigned int un = neg ? -n : n;
    int i = 0;
    while (un > 0)
    {
        s[i++] = base[un % base_len];
        un /= base_len;
    }
    if (neg)
        s[i++] = '-';
    s[i] = '\0';

    for (int j = 0; j < i / 2; j++)
    {
        char tmp = s[j];
        s[j] = s[i - 1 - j];
        s[i - 1 - j] = tmp;
    }

    return s;
}

// int main(void)
//{
// char s[100];
// printf("%s\n", my_itoa_base(42, s, "0123456789ABCDEF"));
// printf("%s\n",my_itoa_base(32, s, "0123456789abcdef"));
// printf("%s\n",my_itoa_base(12, s, "01"));
// printf("%s\n",my_itoa_base(80, s, "0123456"));
//}
