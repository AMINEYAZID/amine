#include <assert.h>
#include <err.h>
#include <errno.h>
#include <stddef.h>
#include <stdlib.h>
#include <unistd.h>

static int rotate_char(int c, int rotation, int base, int range)
{
    if (c >= base && c < base + range)
    {
        int pos = c - base;
        pos = (pos + rotation) % range;
        if (pos < 0)
            pos += range;
        return base + pos;
    }
    return c;
}

int main(int argc, char *argv[])
{
    if (argc < 2)
        return 0;

    int rotation = atoi(argv[1]);
    char buffer[1024];
    ssize_t bytes_read;

    while ((bytes_read = read(STDIN_FILENO, buffer, sizeof(buffer))) > 0)
    {
        for (ssize_t i = 0; i < bytes_read; i++)
        {
            char c = buffer[i];
            c = rotate_char(c, rotation, 'a', 26);
            c = rotate_char(c, rotation, 'A', 26);
            c = rotate_char(c, rotation, '0', 10);
            buffer[i] = c;
        }

        ssize_t bytes_written = 0;
        while (bytes_written < bytes_read)
        {
            ssize_t result = write(STDOUT_FILENO, buffer + bytes_written,
                                   bytes_read - bytes_written);
            if (result == -1)
            {
                if (errno == EINTR)
                    continue;
                return 1;
            }
            bytes_written += result;
        }
    }

    if (bytes_read == -1)
        return 1;
    return 0;
}
