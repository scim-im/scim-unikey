
#ifdef HAVE_CONFIG_H
#include "config.h"
#endif

#include <libintl.h>
#include <locale.h>
#include <gtk/gtk.h>

#include "dialog_utils.h"
#include "dlg_main_setup.h"
#include "config_utils.h"
#include "scim_unikey_const.h"

int main(int argc, char** argv)
{
    setlocale(LC_ALL, "");
    bindtextdomain(PACKAGE_NAME, LOCALEDIR);
    textdomain(PACKAGE_NAME);

    gtk_init();

    // The icon lives in the SCIM icon directory, not an icon theme.
    gtk_icon_theme_add_search_path(
        gtk_icon_theme_get_for_display(gdk_display_get_default()), SCIM_ICONDIR);
    gtk_window_set_default_icon_name("scim-unikey");

    GtkWidget* main_dlg = unikey_main_setup_dialog_new(); // create main dlg
    gtk_window_set_title(GTK_WINDOW(main_dlg), "Scim-Unikey setup v" PACKAGE_VERSION);

    UnikeyMainSetupOptions opt; // create option
    set_default_config(&opt); // create default option

    read_config(&opt); // read config

    unikey_main_setup_set_values(GTK_DIALOG(main_dlg), &opt); // set config for dialog

    int ret = run_dialog(GTK_DIALOG(main_dlg));

    if (ret == GTK_RESPONSE_OK) // if pressed OK
    {
        unikey_main_setup_get_values(GTK_DIALOG(main_dlg), &opt); // get config from dialog

        write_config(&opt);

        force_engine_to_reload_config();
    }

    gtk_window_destroy(GTK_WINDOW(main_dlg));

    return 0;
}

