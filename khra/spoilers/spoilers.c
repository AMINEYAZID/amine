#include <assert.h>
#include <err.h>
#include <errno.h>
#include <fcntl.h>
#include <stddef.h>
#include <unistd.h>
int my_isspace(char c)
{
    return (c == ' ' || c == '\f' || c == '\r' || c == '\n' || c == '\t'
            || c == '\v');
}
static int find_last_two_non_whitespace(int fd, off_t size, char res[2])
{
    char c;
    int count = 0;
    off_t pos = size;

    while (pos-- > 0 && count < 2)
    {
        if (lseek(fd, pos, SEEK_SET) == -1)
            return -1;

        if (read(fd, &c, 1) != 1)
            return -1;

        if (!my_isspace(c))
        {
            res[1 - count] = c;
            count++;
        }
    }
    return count == 2 ? 0 : -1;
}

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        write(2, "Invalid number of arguments\n", 28);
        return 1;
    }

    int fd = open(argv[1], O_RDONLY);
    if (fd == -1)
    {
        write(2, "Could not open file\n", 20);
        return 1;
    }

    off_t size = lseek(fd, 0, SEEK_END);
    if (size == -1)
    {
        write(2, "Seek error\n", 11);
        close(fd);
        return 1;
    }

    if (size < 2)
    {
        write(2, "File is not long enough\n", 24);
        close(fd);
        return 1;
    }

    char res[2];
    if (find_last_two_non_whitespace(fd, size, res) == -1)
    {
        write(2, "File is not long enough\n", 24);
        close(fd);
        return 1;
    }

    write(1, res, 2);
    write(1, "\n", 1);
    close(fd);
    return 0;
}
