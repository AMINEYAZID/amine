#include <fcntl.h>
#include <unistd.h>

int create_file_755(const char *path)
{
    int fd = open(path, O_CREAT | O_RDONLY, 0755);
    if (fd == -1)
        return 1;
    if (close(fd) == -1)
        return 1;
    return 0;
}
