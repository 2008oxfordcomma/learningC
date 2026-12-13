CC = gcc
TARGET = app

CFLAGS = -std=c99 -Wall -Wextra -Wpedantic -Wshadow -Wformat=2 -Wconversion -Wdouble-promotion -Wnull-dereference -Wundef -g

LDFLAGS = -fsanitize=address,undefined
CFLAGS += $(LDFLAGS)

SRCS = $(wildcard *.c)
OBJS = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(LDFLAGS) -o $(TARGET) $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean
