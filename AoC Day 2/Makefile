CC = gcc
TARGET = app

# Strict C99 warnings & debug symbols
CFLAGS = -std=c99 -Wall -Wextra -Wpedantic -Wshadow -Wformat=2 -Wconversion -Wdouble-promotion -Wnull-dereference -Wundef -g

# Runtime memory & undefined behavior sanitizers
LDFLAGS = -fsanitize=address,undefined
CFLAGS += $(LDFLAGS)

# Automatically find all .c files in the current directory
SRCS = $(wildcard *.c)
OBJS = $(SRCS:.c=.o)

# Default action when you type 'make'
all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(LDFLAGS) -o $(TARGET) $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Clean up compiled files
clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean
