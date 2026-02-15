#include <assert.h>
#include <err.h>
#include <errno.h>
#include <fcntl.h>
#include <stddef.h>
#include <unistd.h>

int main(int argc, char *argv[])
{
    if (argc != 2)
        return 1;

    int fd = open(argv[1], O_RDONLY);
    if (fd == -1)
        return 1;

    char buffer[1024];
    ssize_t bytes_read;

    while ((bytes_read = read(fd, buffer, sizeof(buffer))) > 0)
    {
        ssize_t bytes_written = 0;

        while (bytes_written < bytes_read)
        {
            ssize_t result = write(STDOUT_FILENO, buffer + bytes_written,
                                   bytes_read - bytes_written);

            if (result == -1)
            {
                close(fd);
                return 1;
            }

            bytes_written += result;
        }
    }

    if (bytes_read == -1)
    {
        close(fd);
        return 1;
    }

    if (close(fd) == -1)
        return 1;

    return 0;
}
