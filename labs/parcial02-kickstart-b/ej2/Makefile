# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g -fsanitize=address -fno-stack-protector

all: tests main

# Build targets
main: main.c game.c game.h list.o
	$(CC) $(CFLAGS) -o main main.c game.c list.o

tests: tests.c game.c game.h list.o
	$(CC) $(CFLAGS) -o tests tests.c game.c list.o

# Run target
run: main
	./main

# Clean target
clean:
	rm -f main tests
