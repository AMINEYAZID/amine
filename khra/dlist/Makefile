CC = gcc
CFLAGS = -std=c99 -pedantic -Werror -Wall -Wextra -Wvla

SRC_BASIC = dlist.c
SRC_ADVANCED = dlist1.c
OBJ_BASIC = $(SRC_BASIC:.c=.o)
OBJ_ADVANCED = $(SRC_ADVANCED:.c=.o)

LIBRARY = libdlist.a

all: library

library: $(OBJ_BASIC) $(OBJ_ADVANCED)
	ar rcs $(LIBRARY) $(OBJ_BASIC) $(OBJ_ADVANCED)

$(OBJ_BASIC): %.o: %.c dlist.h
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_ADVANCED): %.o: %.c dlist.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ_BASIC) $(OBJ_ADVANCED) $(LIBRARY)

.PHONY: all library clean
