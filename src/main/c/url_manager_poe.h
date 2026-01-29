// url_bar.h
#ifndef URL_BAR_H
#define URL_BAR_H

#include <gtk/gtk.h>
#include <webkit2/webkit2.h>
#include "load_page.h"
#include "project.h"

typedef struct {
    GtkWidget *url_box;
    GtkEntry  *url_entry;
} UrlBar;

UrlBar add_url_bar(WebKitWebView *web_view);

#endif // URL_BAR_H