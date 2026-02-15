#include <err.h>
#include <errno.h>
#include <stddef.h>
#include <stdio.h>

void display_square(int width)
{
    if (width <= 0)
    {
        return;
    }
    int n = width;
    if (n % 2 == 0)
    {
        n++;
    }
    int rows = (n + 1) / 2;
    for (int i = 0; i < rows; i++)
    {
        if (i == 0 || i == rows - 1)
        {
            for (int j = 0; j < n; j++)
            {
                putchar('*');
            }
        }
        else
        {
            putchar('*');
            for (int j = 0; j < n - 2; j++)
            {
                putchar(' ');
            }
            putchar('*');
        }
        putchar('\n');
    }
}
