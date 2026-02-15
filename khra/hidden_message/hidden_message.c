#define _POSIX_C_SOURCE 200809L
#include <err.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, const char *argv[])
{
    if (argc < 2)
        err(1, "Couldn't find the input file");

    FILE *f = fopen(argv[1], "r");
    if (!f)
        err(1, "Could not open file");

    if (fseek(f, 3, SEEK_CUR) == -1)
        err(1, "Could not fseek");

    char *buff = malloc(sizeof(char) * 32);

    if (!buff)
    {
        fclose(f);
        err(1, "Could not malloc buffer");
    }

    size_t n = 32;
    ssize_t res = getdelim(&buff, &n, ';', f);

    while (res != -1)
    {
        if (fwrite(buff, sizeof(char), 1, stdout) != 1)
            err(1, "Could not write");
        if (fseek(f, 3, SEEK_CUR) == -1)
            err(1, "Could not fseek");
        res = getdelim(&buff, &n, ';', f);
    }
    putchar('\n');

    free(buff);
    if (fclose(f) == -1)
        err(1, "Could not close file");

    return 0;
}
