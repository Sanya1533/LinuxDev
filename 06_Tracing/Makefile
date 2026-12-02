CC ?= cc
CFLAGS ?= -O2
CFLAGS += -std=c11 -Wall -Wextra -Wpedantic -Werror
PREFIX ?= /usr
BINDIR = $(PREFIX)/bin
LIBDIR = $(PREFIX)/lib64/safemove

.PHONY: all test install clean

all: move libprotect.so

move: move.c
	$(CC) $(CFLAGS) $< -o $@

libprotect.so: protect.c
	$(CC) $(CFLAGS) -fPIC -shared $< -o $@ -ldl

test: all
	sh ./test.sh

install: all
	install -D -m 755 move $(DESTDIR)$(BINDIR)/move
	install -D -m 755 safemove $(DESTDIR)$(BINDIR)/safemove
	install -D -m 755 libprotect.so $(DESTDIR)$(LIBDIR)/libprotect.so

clean:
	$(RM) move libprotect.so
