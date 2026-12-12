AC_INIT([guess], [2.0], [alexk@localhost])
AM_INIT_AUTOMAKE([foreign -Wall])
AC_CONFIG_MACRO_DIRS([m4])
AM_GNU_GETTEXT_VERSION([0.21])
AM_GNU_GETTEXT([external])
AC_CONFIG_SRCDIR([guess.c])
AC_CONFIG_HEADERS([config.h])

AC_PROG_CC
AC_PATH_PROG([DOXYGEN], [doxygen])
AC_PATH_PROG([HELP2MAN], [help2man])
AS_IF([test -z "$DOXYGEN"], [AC_MSG_ERROR([doxygen is required])])
AS_IF([test -z "$HELP2MAN"], [AC_MSG_ERROR([help2man is required])])

AC_CONFIG_FILES([Makefile Doxyfile po/Makefile.in])
AC_OUTPUT
