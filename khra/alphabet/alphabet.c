#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    char letter;
    for (letter = 'a'; letter <= 'z'; letter++)
    {
        putchar(letter);
        if (letter != 'z')
        {
            putchar(' ');
        }
    }
    putchar('\n');
    return 0;
}
