CC ?= cc
CFLAGS ?= -O0 -g
CFLAGS += -Wall -Wextra -Wpedantic
GDB ?= gdb
PREFIX ?= /usr
BINDIR = $(PREFIX)/bin

TEST_OUTPUTS = divisible-by-5.out items-28-35.out

.PHONY: all test install clean

all: range

range: range.c
	$(CC) $(CFLAGS) $< -o $@

test: range
	$(GDB) --batch --quiet -x divisible-by-5.gdb ./range | grep '^@@@' > divisible-by-5.out
	cmp divisible-by-5.out divisible-by-5.expected
	$(GDB) --batch --quiet -x items-28-35.gdb ./range | grep '^@@@' > items-28-35.out
	cmp items-28-35.out items-28-35.expected

install: range
	install -D -m 755 range $(DESTDIR)$(BINDIR)/range

clean:
	$(RM) range $(TEST_OUTPUTS)
