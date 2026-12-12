SUBDIRS = po

AM_CPPFLAGS = -DLOCALEDIR='"$(localedir)"'
AM_CFLAGS = -Wall -Wextra -Wpedantic -std=c99

bin_PROGRAMS = guess
guess_SOURCES = guess.c

man_MANS = guess.1

TESTS = test.sh
TEST_EXTENSIONS = .sh
SH_LOG_COMPILER = $(SHELL)

all-local: doxygen-doc/html/index.html

guess.1: guess
	LC_ALL=C $(HELP2MAN) --no-info --name="Number guessing game" ./guess > $@

mainpage.md: guess
	LC_ALL=C ./guess --help-md > $@

doxygen-doc/html/index.html: Doxyfile mainpage.md guess.c
	$(DOXYGEN) Doxyfile

install-data-local: doxygen-doc/html/index.html
	$(MKDIR_P) $(DESTDIR)$(docdir)/html
	cp -R doxygen-doc/html/. $(DESTDIR)$(docdir)/html/

uninstall-local:
	rm -rf $(DESTDIR)$(docdir)/html

clean-local:
	rm -rf doxygen-doc

CLEANFILES = guess.1 mainpage.md
EXTRA_DIST = Doxyfile.in test.sh guess.spec

.PHONY: all-local install-data-local uninstall-local clean-local
