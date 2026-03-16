// main.c
#include <gtk/gtk.h>
#include <webkit2/webkit2.h>

#include "cookies.h"            // add_cookie()
#include "dialog_version.h"     // on_show_version_activate()
#include "load_page.h"          // load_page()
#include "menu_exit.h"          // on_exit_menu_item_activate()
#include "url_manager_poe.h"    // add_url_bar(), on_go_button_clicked(), etc.
#include "menu_bookmark_poe.h"  // add_bookmark_menu(), on_menu_item_clicked()
#include "project.h"            // START_PAGE, PROJECT_NAME, version macros, etc.

int main(int argc, char *argv[])
{
    gtk_init(&argc, &argv);

    GtkWidget *window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(window), PROJECT_NAME);
    gtk_window_set_default_size(GTK_WINDOW(window), 800, 600);

    g_signal_connect(window, "destroy", G_CALLBACK(gtk_main_quit), NULL);

    // Create a WebKitWebContext (needed for persistent cookies)
    WebKitWebContext *web_context = webkit_web_context_new();

    // Set up persistent cookie storage
    add_cookie(web_context);

    // Create the web view using our context
    WebKitWebView *web_view = WEBKIT_WEB_VIEW(webkit_web_view_new_with_context(web_context));

    // Load the starting page
    load_page(web_view, START_PAGE);

    // Create and set up the URL bar (returns struct with url_box and url_entry)
    UrlBar url_bar = add_url_bar(web_view);

    // ──────────────────────────────────────────────
    // Menu bar
    // ──────────────────────────────────────────────
    GtkWidget *menu_bar = gtk_menu_bar_new();

    // ── File menu ─────────────────────────────────
    GtkWidget *file_menu = gtk_menu_new();

    // AutoClick item (goes through all bots except Start/API)
    GtkWidget *autoclick_item = gtk_menu_item_new_with_label("AutoClick all bots");
    g_signal_connect(autoclick_item, "activate",
                     G_CALLBACK(on_autoclick_activate), url_bar.url_entry);
    gtk_menu_shell_append(GTK_MENU_SHELL(file_menu), autoclick_item);

    // Optional separator
    gtk_menu_shell_append(GTK_MENU_SHELL(file_menu),
                          gtk_separator_menu_item_new());

    // Bookmark submenu
    GtkWidget *bookmark_menu_item = add_bookmark_menu(url_bar.url_entry);
    gtk_menu_shell_append(GTK_MENU_SHELL(file_menu), bookmark_menu_item);

    // Exit item
    GtkWidget *exit_menu_item = gtk_menu_item_new_with_label("Exit");
    g_signal_connect(exit_menu_item, "activate",
                     G_CALLBACK(on_exit_menu_item_activate), NULL);
    gtk_menu_shell_append(GTK_MENU_SHELL(file_menu), exit_menu_item);

    // Attach File menu to menu bar
    GtkWidget *file_menu_item = gtk_menu_item_new_with_label("File");
    gtk_menu_item_set_submenu(GTK_MENU_ITEM(file_menu_item), file_menu);
    gtk_menu_shell_append(GTK_MENU_SHELL(menu_bar), file_menu_item);

    // ── About menu ─────────────────────────────────
    GtkWidget *about_menu = gtk_menu_new();

    GtkWidget *show_version_menu_item = gtk_menu_item_new_with_label("Show Version");
    g_signal_connect(show_version_menu_item, "activate",
                     G_CALLBACK(on_show_version_activate), window);
    gtk_menu_shell_append(GTK_MENU_SHELL(about_menu), show_version_menu_item);

    GtkWidget *about_menu_item = gtk_menu_item_new_with_label("About");
    gtk_menu_item_set_submenu(GTK_MENU_ITEM(about_menu_item), about_menu);
    gtk_menu_shell_append(GTK_MENU_SHELL(menu_bar), about_menu_item);

    // ──────────────────────────────────────────────
    // Layout: menu bar + url bar + web view
    // ──────────────────────────────────────────────
    GtkWidget *vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);

    gtk_box_pack_start(GTK_BOX(vbox), menu_bar,          FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(vbox), url_bar.url_box,   FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(vbox), GTK_WIDGET(web_view), TRUE, TRUE, 0);

    gtk_container_add(GTK_CONTAINER(window), vbox);

    // Show everything and run
    gtk_widget_show_all(window);
    gtk_main();

    // Optional: cleanup (not strictly needed in this simple app)
    g_object_unref(web_context);

    return 0;
}