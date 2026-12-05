AM_CFLAGS = -Wall -Wextra -Wpedantic

bin_PROGRAMS = rhasher
rhasher_SOURCES = rhasher.c
rhasher_LDADD = $(RHASH_LIBS) $(READLINE_LIBS)

TESTS = test.sh
TEST_EXTENSIONS = .sh
SH_LOG_COMPILER = $(SHELL)

EXTRA_DIST = test.sh rhasher.spec

MAINTAINERCLEANFILES = \
	$(top_srcdir)/aclocal.m4 \
	$(top_srcdir)/config.h.in \
	$(top_srcdir)/configure \
	$(top_srcdir)/Makefile.in \
	$(top_srcdir)/compile \
	$(top_srcdir)/depcomp \
	$(top_srcdir)/install-sh \
	$(top_srcdir)/missing \
	$(top_srcdir)/test-driver

maintainer-clean-local:
	rm -rf $(top_srcdir)/autom4te.cache
