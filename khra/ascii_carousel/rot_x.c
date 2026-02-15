#include <stddef.h>

void rot_x(char *s, int x)
{
    if (s == NULL)
        return;
    x = x % 26;
    if (x < 0)
        x += 26;

    for (size_t i = 0; s[i] != '\0'; i++)
    {
        char c = s[i];

        if (c >= 'A' && c <= 'Z')
        {
            s[i] = 'A' + (c - 'A' + x) % 26;
        }
        else if (c >= 'a' && c <= 'z')
        {
            s[i] = 'a' + (c - 'a' + x) % 26;
        }
    }
}
