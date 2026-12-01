CC = gcc
CFLAGS = -std=c99 -Wall -Wextra

all: programa

programa: main.c stack.c stack.h
	$(CC) $(CFLAGS) main.c stack.c -o programa

clean:
	rm -f programa
