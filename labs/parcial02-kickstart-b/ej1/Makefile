# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g -fsanitize=address -fno-stack-protector

all: tests ejemplo

# Build targets
tests: tests.c tren.c tren.h
	$(CC) $(CFLAGS) -o tests tests.c tren.c

ejemplo: ejemplo.c tren.c tren.h
	$(CC) $(CFLAGS) -o ejemplo ejemplo.c tren.c

# Run target
run: tests
	./tests

# Clean target
clean:
	rm -f tests ejemplo
