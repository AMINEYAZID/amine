#include <err.h>
#include <fcntl.h>
#include <unistd.h>

// read(1) + write(1) + lseek(1)
static void read1(int fd)
{
    char buf[1];
    int res = 1;
    while (res)
    {
        res = read(fd, buf, 1);
        if (res == -1)
            err(1, "Error reading");
        if (write(STDOUT_FILENO, buf, res) == -1)
            err(1, "Error writing");
        if (res && lseek(fd, 1, SEEK_CUR) == -1)
            err(1, "Error seeking");
    }
}

int main(int argc, const char *argv[])
{
    if (argc != 2)
        return 1;
    int fd = open(argv[1], O_RDONLY);
    if (fd == -1)
        err(1, "Could not open file");

    // Choose your implementation
    read1(fd);

    // if (close(fd) == -1)
    //   err(1, "Could not close file");
    return 0;
}
