ACLOCAL_AMFLAGS = -I m4

AM_CFLAGS = -Wall -Wextra -Wpedantic -std=c99

lib_LTLIBRARIES = libbuf.la
libbuf_la_SOURCES = buf.c
libbuf_la_LDFLAGS = -version-info 1:0:0 -no-undefined

include_HEADERS = buf.h

check_PROGRAMS = test_buf
test_buf_SOURCES = test_buf.c
test_buf_CFLAGS = $(AM_CFLAGS) $(CHECK_CFLAGS)
test_buf_LDADD = libbuf.la $(CHECK_LIBS)

TESTS = test_buf
CLEANFILES = *.gcda *.gcno *.gcov

coverage:
	$(MAKE) clean
	$(MAKE) check CFLAGS="$(CFLAGS) --coverage" LDFLAGS="--coverage"
	gcov -b -c -o .libs buf.c

EXTRA_DIST = UNLICENSE libbuf.spec

.PHONY: coverage
