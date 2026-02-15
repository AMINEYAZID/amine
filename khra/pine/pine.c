#include <assert.h>
#include <err.h>
#include <errno.h>
#include <stddef.h>
#include <stdio.h>

int pine(unsigned n)
{
    if (n < 3)
        return 1;
    unsigned i = 0;
    unsigned j = 0;
    unsigned width = 2 * n - 1;
    unsigned middle = width / 2;
    for (i = 0; i < n; i++)
    {
        for (j = 0; j <= middle + i; j++)
        {
            if (j >= middle - i && j <= middle + i)
                putchar('*');
            else
                putchar(' ');
        }
        putchar('\n');
    }
    for (i = 0; i < n / 2; i++)
    {
        for (j = 0; j <= middle; j++)
        {
            if (j == middle)
            {
                putchar('*');
            }
            else
            {
                putchar(' ');
            }
        }

        putchar('\n');
    }
    return 0;
}
