CC = gcc
CFLAGS = -std=c99 -pedantic -Werror -Wall -Wextra -Wvla

all: sieve.c
	$(CC) $(CFLAGS) -c sieve.c -o sieve.o
sieve: sieve.o
clean:
	$(RM) $(OBJS) $(TARGET)

