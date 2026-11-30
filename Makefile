CC := gcc
CFLAGS := -Wall -Werror -std=c17
TARGET := main

.PHONY: all clean

all: $(TARGET)

clean:
	rm -f main environment.i environment.o

$(TARGET): environment.o
	$(CC) $^ -o $@

environment.o: environment.c
	$(CC) $(CFLAGS) -c $< -o $@


