SUBDIRS = po

AM_CPPFLAGS = -DLOCALEDIR='"$(localedir)"'
AM_CFLAGS = -Wall -Wextra -Wpedantic

bin_PROGRAMS = guess
guess_SOURCES = guess.c

TESTS = test.sh
TEST_EXTENSIONS = .sh
SH_LOG_COMPILER = $(SHELL)

EXTRA_DIST = test.sh guess.spec
