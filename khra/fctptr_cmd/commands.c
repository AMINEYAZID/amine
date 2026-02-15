
#include "commands.h"

#include <err.h>
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int help(const char *arg)
{
    if (arg != NULL)
    {
        fprintf(stderr, "error%s\n", arg);
        return 1;
    }
    printf("The available commands are:\n");
    printf("help\n");
    printf("hello\n");
    printf("print string\n");
    printf("exit\n");
    printf("cat file\n");
    return 0;
}

int hello(const char *arg)
{
    if (arg != NULL)
    {
        fprintf(stderr, "error%s\n", arg);
        return 1;
    }
    printf("hello\n");
    return 0;
}

int print(const char *arg)
{
    if (arg == NULL)
    {
        fprintf(stderr, "fctptr_cmd: print requires one argument\n");
        return 1;
    }
    printf("%s\n", arg);
    return 0;
}

int myexit(const char *arg)
{
    if (arg != NULL)
    {
        fprintf(stderr, "error%s\n", arg);
        return 1;
    }
    exit(0);
}

int cat(const char *arg)
{
    if (arg == NULL)
    {
        fprintf(stderr, "fctptr_cmd: cat requires one argument\n");
        return 1;
    }

    int fd = open(arg, O_RDONLY);
    if (fd == -1)
    {
        fprintf(stderr, "fctptr_cmd: unable to open file '%s'\n", arg);
        return 1;
    }

    char buffer[1024];
    ssize_t bytes_read;

    while ((bytes_read = read(fd, buffer, sizeof(buffer))) > 0)
    {
        if (write(STDOUT_FILENO, buffer, bytes_read) != bytes_read)
        {
            close(fd);
            fprintf(stderr, "fctptr_cmd: write error\n");
            return 1;
        }
    }

    if (bytes_read == -1)
    {
        fprintf(stderr, "fctptr_cmd: read error\n");
        close(fd);
        return 1;
    }

    close(fd);
    return 0;
}
