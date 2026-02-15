CC = gcc
CFLAGS = -std=c99 -pedantic -Werror -Wall -Wextra -Wvla
AR = ar
ARFLAGS = rcs

TARGET_LIB = libbinary_tree.a
SOURCES = binary_tree_dynamic.c
OBJECTS = $(SOURCES:.c=.o)

all: library

library: $(TARGET_LIB)

$(TARGET_LIB): $(OBJECTS)
	$(AR) $(ARFLAGS) $@ $^

%.o: %.c binary_tree_dynamic.h
	$(CC) $(CFLAGS) -c $< -o $@

TEST_SOURCE = test_binary_tree.c
TEST_TARGET = test_binary_tree

test: $(TEST_TARGET)

$(TEST_TARGET): $(SOURCES) $(TEST_SOURCE)
	$(CC) $(CFLAGS) -o $@ $(SOURCES) $(TEST_SOURCE)

clean:
	rm -f $(OBJECTS) $(TARGET_LIB) $(TEST_TARGET)

.PHONY: all library clean test
