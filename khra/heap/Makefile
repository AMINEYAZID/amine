CC = gcc
CFLAGS = -std=c99 -pedantic -Werror -Wall -Wextra -Wvla
SRC = create.c add.c pop.c del.c print.c
OBJ = $(SRC:.c=.o)
TARGET = libheap.a

.PHONY: all library clean

all: library

library: $(TARGET)

$(TARGET): $(OBJ)
	ar rcs $@ $^   

%.o: %.c heap.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(TARGET)
