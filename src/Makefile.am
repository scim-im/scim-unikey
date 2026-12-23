AM_CPPFLAGS = \
    -I$(top_srcdir)/ukengine \
    -DSCIM_ICONDIR=\"@SCIM_ICONDIR@\" \
    -DLIBEXECDIR=\"$(libexecdir)\"

imenginedir             = @SCIM_MODULEDIR@/IMEngine
imengine_LTLIBRARIES    = unikey.la
unikey_la_SOURCES       = \
    im_engine.cpp \
    unikey_instance.cpp \
    utils.cpp

noinst_HEADERS = \
    im_engine.h \
    scim_unikey_const.h \
    utils.h

unikey_la_LIBADD        = $(top_builddir)/ukengine/libunikey-scim.la
unikey_la_CFLAGS        = @SCIM_CFLAGS@
unikey_la_CXXFLAGS      = @SCIM_CFLAGS@
unikey_la_LIBADD       += @SCIM_LIBS@
unikey_la_LDFLAGS       = -avoid-version -module @LIBTOOL_EXPORT_OPTIONS@


# SCIM loads modules with dlopen(3); the libtool archives are not needed.
install-data-hook:
	rm -f $(DESTDIR)$(imenginedir)/unikey.la

uninstall-hook:
	rm -f $(DESTDIR)$(imenginedir)/unikey.so
