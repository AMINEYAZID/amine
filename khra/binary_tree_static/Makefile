CC = gcc
CFLAGS = -std=c99 -pedantic -Werror -Wall -Wextra -Wvla

LIBRARY = libbinary_tree.a

SRC = binary_tree_static.c
OBJ = $(SRC:.c=.o)

all: library

library: $(LIBRARY)

$(LIBRARY): $(OBJ)
	ar rcs $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(RM) $(OBJ) $(LIBRARY)

.PHONY: all library clean


