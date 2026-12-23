if SCIM_BUILD_SETUP

AM_CPPFLAGS = \
    -I$(top_srcdir)/ukengine \
    -I$(top_srcdir)/src \
    -DSCIM_ICONDIR=\"@SCIM_ICONDIR@\" \
    -DGLADE_DATA_DIR=\"$(pkgdatadir)/setup\" \
    -DLOCALEDIR=\"$(localedir)\" \
    -DLIBEXECDIR=\"$(libexecdir)\"

noinst_HEADERS = \
    dlg_main_setup.h \
    dlg_macro_table.h \
    config_utils.h \
    dialog_utils.h

glade_DATA = \
    setup-main.ui \
    setup-macro.ui

gladedir = $(pkgdatadir)/setup

EXTRA_DIST = $(glade_DATA)


libexec_PROGRAMS = scim-setup-unikey

scim_setup_unikey_SOURCES = \
    unikey_setup.cpp \
    dlg_main_setup.cpp \
    dlg_macro_table.cpp \
    config_utils.cpp

scim_setup_unikey_CXXFLAGS = \
    @GTK_CFLAGS@ \
    @SCIM_CFLAGS@ \
    @GIO_CFLAGS@

scim_setup_unikey_LDADD = \
    $(top_builddir)/ukengine/libunikey-scim.la \
    @GTK_LIBS@ \
    @SCIM_LIBS@ \
    @GIO_LIBS@

# helper module: for launch setup
helperdir                   = @SCIM_MODULEDIR@/Helper
helper_LTLIBRARIES          = unikey-helper.la
unikey_helper_la_SOURCES    = scim_unikey_helper.cpp

unikey_helper_la_CFLAGS     = @SCIM_CFLAGS@
unikey_helper_la_CXXFLAGS   = $(unikey_helper_la_CFLAGS)
unikey_helper_la_LIBADD     = @SCIM_LIBS@
unikey_helper_la_LDFLAGS    = -avoid-version -module @LIBTOOL_EXPORT_OPTIONS@

# SCIM loads modules with dlopen(3); the libtool archives are not needed.
install-data-hook:
	rm -f $(DESTDIR)$(helperdir)/unikey-helper.la

uninstall-hook:
	rm -f $(DESTDIR)$(helperdir)/unikey-helper.so

endif
