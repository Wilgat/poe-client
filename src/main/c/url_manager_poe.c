// url_manager_poe.c
#include "url_manager_poe.h"
#include <gtk/gtk.h>
#include <webkit2/webkit2.h>
#include <glib.h>
#include <glib-object.h>
#include <string.h>

// External declaration — assuming these are defined in a header or elsewhere
extern void inject_auto_follow_script(WebKitWebView *web_view);

// List of bot URLs that should trigger auto-follow
static const char *auto_follow_urls[] = {
    ROCKYLINUX_PAGE,
    CIRCUIT_ANALYSIS,
    CIRCUIT_DESIGNER,
    ESP32_MASTER,
    KOTIN_MASTER,
    NA_NEWS,
    OPENCART_MASTER,
    POKADOTJS_AI,
    PYTHON_YODA,
    RUST_MASTER,
    STORY_UNIVERSE,
    SVG_ICON_DESIGNER,
    NULL  // sentinel
};

// Delayed injection function (same as before)
static gboolean delayed_auto_follow(gpointer user_data)
{
    WebKitWebView *web_view = WEBKIT_WEB_VIEW(user_data);

    if (WEBKIT_IS_WEB_VIEW(web_view)) {
        inject_auto_follow_script(web_view);
    }

    return G_SOURCE_REMOVE;  // run once
}

// Main callback: updates URL bar AND checks if we landed on a bot page
static void on_uri_changed(GObject *object, GParamSpec *pspec, gpointer user_data)
{
    WebKitWebView *web_view = WEBKIT_WEB_VIEW(object);
    const gchar *uri = webkit_web_view_get_uri(web_view);

    // Update the URL entry (your original behavior)
    if (uri && strlen(uri) > 0) {
        gtk_entry_set_text(GTK_ENTRY(user_data), uri);
    }

    // NEW: Check if the loaded page is one of the auto-follow bots
    if (uri) {
        for (int i = 0; auto_follow_urls[i] != NULL; i++) {
            if (g_strcmp0(uri, auto_follow_urls[i]) == 0) {
                // Schedule safe delayed injection
                g_timeout_add(500, delayed_auto_follow, web_view);
                break;  // no need to check further
            }
        }
    }
}

void on_go_button_clicked(GtkButton *button, gpointer user_data)
{
    GtkEntry *entry = GTK_ENTRY(user_data);
    const gchar *url = gtk_entry_get_text(entry);

    WebKitWebView *web_view = g_object_get_data(G_OBJECT(entry), "web_view");
    if (WEBKIT_IS_WEB_VIEW(web_view)) {
        load_page(web_view, url);
    }
}

UrlBar add_url_bar(WebKitWebView *web_view)
{
    UrlBar url_bar;

    url_bar.url_entry = GTK_ENTRY(gtk_entry_new());
    gtk_entry_set_text(url_bar.url_entry, START_PAGE);
    g_object_set_data(G_OBJECT(url_bar.url_entry), "web_view", web_view);

    GtkWidget *go_button = gtk_button_new_with_label("Go");
    g_signal_connect(go_button, "clicked", G_CALLBACK(on_go_button_clicked), url_bar.url_entry);

    // This single line handles BOTH URL bar updates AND auto-follow detection
    g_signal_connect(web_view, "notify::uri", G_CALLBACK(on_uri_changed), url_bar.url_entry);

    url_bar.url_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 5);
    gtk_box_pack_start(GTK_BOX(url_bar.url_box), GTK_WIDGET(url_bar.url_entry), TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(url_bar.url_box), go_button, FALSE, FALSE, 0);

    return url_bar;
}