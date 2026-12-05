AC_INIT([rhasher], [1.0], [alexk@localhost])
AM_INIT_AUTOMAKE([foreign -Wall])
AC_CONFIG_SRCDIR([rhasher.c])
AC_CONFIG_HEADERS([config.h])

AC_PROG_CC
AC_CHECK_FUNCS([getline], [],
    [AC_MSG_ERROR([getline is required])])

AC_CHECK_HEADERS([rhash.h], [],
    [AC_MSG_ERROR([librhash headers are required])])
save_LIBS=$LIBS
AC_CHECK_LIB([rhash], [rhash_msg],
    [RHASH_LIBS="-lrhash"],
    [AC_MSG_ERROR([librhash is required])])
LIBS=$save_LIBS
AC_SUBST([RHASH_LIBS])

AC_ARG_WITH([readline],
    [AS_HELP_STRING([--without-readline],
        [build with getline even if readline is available])],
    [], [with_readline=check])

READLINE_LIBS=
AS_IF([test "x$with_readline" != xno], [
    AC_CHECK_HEADERS([readline/readline.h],
        [have_readline_header=yes], [have_readline_header=no])
    save_LIBS=$LIBS
    AC_CHECK_LIB([readline], [readline],
        [have_readline_library=yes], [have_readline_library=no])
    LIBS=$save_LIBS

    AS_IF([test "x$have_readline_header" = xyes &&
           test "x$have_readline_library" = xyes], [
        AC_DEFINE([USE_READLINE], [1],
            [Define to use GNU Readline for command input])
        READLINE_LIBS="-lreadline"
        AC_MSG_NOTICE([building with readline])
    ], [
        AS_IF([test "x$with_readline" = xyes],
            [AC_MSG_ERROR([readline was requested but not found])])
        AC_MSG_NOTICE([building with getline])
    ])
], [
    AC_MSG_NOTICE([building with getline])
])
AC_SUBST([READLINE_LIBS])

AC_CONFIG_FILES([Makefile])
AC_OUTPUT
