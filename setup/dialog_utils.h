#pragma once

#include <gtk/gtk.h>

// GTK4 removed gtk_dialog_run (). Run a modal dialog in a nested main loop
// and return the response id, which keeps the synchronous setup flow.
static inline int run_dialog(GtkDialog* dialog)
{
    struct RunData { GMainLoop* loop; int response; };
    RunData data = { g_main_loop_new(NULL, FALSE), GTK_RESPONSE_NONE };

    gulong handler = g_signal_connect(dialog, "response",
        G_CALLBACK(+[](GtkDialog*, int response, gpointer user_data) {
            RunData* d = static_cast<RunData*>(user_data);
            d->response = response;
            g_main_loop_quit(d->loop);
        }), &data);

    // Closing a GtkDialog (Escape, window close) responds and then destroys
    // it; hide it instead, since the caller reads and destroys it later.
    gtk_window_set_hide_on_close(GTK_WINDOW(dialog), TRUE);
    gtk_window_set_modal(GTK_WINDOW(dialog), TRUE);
    g_object_ref(dialog);
    gtk_window_present(GTK_WINDOW(dialog));
    g_main_loop_run(data.loop);

    g_signal_handler_disconnect(dialog, handler);
    g_object_unref(dialog);
    g_main_loop_unref(data.loop);

    return data.response;
}
