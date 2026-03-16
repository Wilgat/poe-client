// menu_bookmark_poe.h
#ifndef MENU_BOOKMARK_POE_H
#define MENU_BOOKMARK_POE_H

#include <gtk/gtk.h>
#include <webkit2/webkit2.h>
#include "project.h"
#include "load_page.h"

GtkWidget* add_bookmark_menu(GtkEntry *url_entry);

// Callback for individual bookmark menu items
void on_menu_item_clicked(GtkMenuItem *menu_item, gpointer user_data);

// Callback for the AutoClick menu item (called from main.c → File menu)
void on_autoclick_activate(GtkMenuItem *item, gpointer user_data);

#endif // MENU_BOOKMARK_POE_H