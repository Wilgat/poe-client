// menu_bookmark_poe.h
#ifndef menu_bookmark_poe_H
#define menu_bookmark_poe_H

#include <gtk/gtk.h>
#include <webkit2/webkit2.h>
#include "project.h"
#include "load_page.h"

void on_menu_item_clicked(GtkMenuItem *menu_item, gpointer user_data);
GtkWidget* add_bookmark_menu(GtkEntry *url_entry);

#endif