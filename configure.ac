# Process this file with autoconf to produce a configure script.
AC_PREREQ([2.69])

AC_INIT([scim-unikey], [0.3.2], [https://github.com/scim-im/scim-unikey/issues])
AC_CONFIG_SRCDIR([src/scim_unikey_const.h])
AC_CONFIG_HEADERS([config.h])
AC_CONFIG_AUX_DIR([build-aux])
AC_CONFIG_MACRO_DIR([m4])

AM_INIT_AUTOMAKE([foreign])

AM_GNU_GETTEXT_VERSION([0.21])
AM_GNU_GETTEXT([external])

LT_INIT([disable-static])

# Checks for programs.
AC_PROG_CXX
AC_PROG_CC
AC_LANG([C++])

SCIM_VERSION=1.5.0
AC_SUBST(SCIM_VERSION)

PKG_CHECK_MODULES(GIO, [gio-2.0])
PKG_CHECK_MODULES(SCIM, [scim >= $SCIM_VERSION])

# The setup program is a standalone GTK4 application.
AC_ARG_ENABLE([setup-ui],
    AS_HELP_STRING([--disable-setup-ui], [do not build the GTK4 setup program]),
    [], [enable_setup_ui=auto])
SCIM_HAS_GTK=no
if test "x$enable_setup_ui" != "xno"; then
    PKG_CHECK_MODULES(GTK, [gtk4 >= 4.10], [SCIM_HAS_GTK=yes], [SCIM_HAS_GTK=no])
    if test "x$enable_setup_ui" = "xyes" && test "x$SCIM_HAS_GTK" = "xno"; then
        AC_MSG_ERROR([GTK4 is required for the setup program])
    fi
fi
AM_CONDITIONAL(SCIM_BUILD_SETUP, [test "x$SCIM_HAS_GTK" = "xyes"])

# libtool option to control which symbols are exported
# right now, symbols starting with _ are not exported
LIBTOOL_EXPORT_OPTIONS='-export-symbols-regex "^[[^_]].*"'
AC_SUBST(LIBTOOL_EXPORT_OPTIONS)

SCIM_ICONDIR=`$PKG_CONFIG --variable=icondir scim`
SCIM_MODULEDIR=`$PKG_CONFIG --variable=moduledir scim`

if test "x$SCIM_ICONDIR" = "x"; then
  SCIM_ICONDIR=${datadir}/scim/icons
fi
AC_SUBST(SCIM_ICONDIR)

if test "x$SCIM_MODULEDIR" = "x"; then
  SCIM_MODULEDIR=${libdir}/scim-1.0
fi
AC_SUBST(SCIM_MODULEDIR)

AC_CONFIG_FILES([Makefile
  scim-unikey.spec
  src/Makefile
  ukengine/Makefile
  icon/Makefile
  po/Makefile.in
  setup/Makefile
])
AC_OUTPUT
