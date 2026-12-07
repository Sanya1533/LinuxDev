CC = gcc
CFLAGS = -Wall -Wextra -Wpedantic -std=c11 -O2 -g
PREFIX = /usr
bindir = $(PREFIX)/bin

PATCH1 = 0001-command-line-size.patch
PATCH2 = 0002-command-line-symbols.patch
PATCH3 = 0003-command-line-seed.patch

all: maze maze1 maze2 maze3

maze: maze.c
	$(CC) $(CFLAGS) $< -o $@

maze1.c: maze.c $(PATCH1)
	patch -o $@ $< < $(PATCH1)

maze2.c: maze1.c $(PATCH2)
	patch -o $@ $< < $(PATCH2)

maze3.c: maze2.c $(PATCH3)
	patch -o $@ $< < $(PATCH3)

maze1: maze1.c
	$(CC) $(CFLAGS) $< -o $@

maze2: maze2.c
	$(CC) $(CFLAGS) $< -o $@

maze3: maze3.c
	$(CC) $(CFLAGS) $< -o $@

run: all
	./maze
	./maze1 6
	./maze2 '.#' 6
	./maze3 42 '.#' 6

install: maze3
	install -D maze3 $(DESTDIR)$(bindir)/maze

clean:
	rm -f maze maze1 maze2 maze3 maze1.c maze2.c maze3.c

.PHONY: all run install clean
