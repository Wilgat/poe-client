// menu_bookmark_poe.c
#include "menu_bookmark_poe.h"
#include "auto_follow.h"
#include <string.h>
#include <glib.h>

// ──────────────────────────────────────────────
// URLs that should be auto-clicked (excluded: START_PAGE and API_PAGE)
// ──────────────────────────────────────────────
static const char *autoclick_bot_urls[] = {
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
    TESLA_CHINESE,
    BIANQUE,
    RY_IOT,
    JY_FRAME,
    JY_GENERATOR,
    JY_IOT,
    JY_QUARTZ,
    JY_SYSTEM,
    RUOYI,
    ROCKYLINUX_PAGE,
    LIGHTS,
    SDK,
    SPRINGBOOT,
    SHELL,
    FASHION,
    YIJING,
    NULL   // sentinel value
};

// ──────────────────────────────────────────────
// AutoClick state (file scope)
// ──────────────────────────────────────────────
static guint autoclick_timeout_id = 0;
static int   autoclick_current_index = -1;
static WebKitWebView *autoclick_web_view = NULL;
static GtkEntry      *autoclick_url_entry = NULL;

// ──────────────────────────────────────────────
// Auto-follow injection (delayed)
// ──────────────────────────────────────────────
static gboolean delayed_inject(gpointer user_data)
{
    WebKitWebView *web_view = WEBKIT_WEB_VIEW(user_data);

    if (WEBKIT_IS_WEB_VIEW(web_view)) {
        inject_auto_follow_script(web_view);
    }

    return G_SOURCE_REMOVE;
}

// ──────────────────────────────────────────────
// Called when page load finishes → schedule auto-follow
// ──────────────────────────────────────────────
static void on_load_finished(WebKitWebView *web_view,
                             WebKitLoadEvent load_event,
                             gpointer user_data)
{
    if (load_event == WEBKIT_LOAD_FINISHED) {
        g_timeout_add(100, delayed_inject, web_view);
        g_signal_handlers_disconnect_by_func(web_view, on_load_finished, NULL);
    }
}

// ──────────────────────────────────────────────
// AutoClick: load next bot page every ~12 seconds
// ──────────────────────────────────────────────
static gboolean autoclick_next_page(gpointer user_data)
{
    GtkEntry *entry = GTK_ENTRY(user_data);

    if (autoclick_current_index < 0 ||
        autoclick_bot_urls[autoclick_current_index] == NULL ||
        !WEBKIT_IS_WEB_VIEW(autoclick_web_view)) {
        // finished or invalid state
        autoclick_timeout_id = 0;
        autoclick_current_index = -1;
        autoclick_web_view = NULL;
        autoclick_url_entry = NULL;
        g_print("[AUTOCLICK] Sequence finished or cancelled\n");
        return G_SOURCE_REMOVE;
    }

    const char *url = autoclick_bot_urls[autoclick_current_index];
    g_print("[AUTOCLICK] %2d → %s\n", autoclick_current_index, url);

    load_page(autoclick_web_view, url);
    if (entry) {
        gtk_entry_set_text(entry, url);
    }

    autoclick_current_index++;
    return G_SOURCE_CONTINUE;
}

// ──────────────────────────────────────────────
// Start the AutoClick sequence
// ──────────────────────────────────────────────
void on_autoclick_activate(GtkMenuItem *item, gpointer user_data)
{
    GtkEntry *url_entry = GTK_ENTRY(user_data);

    WebKitWebView *web_view = g_object_get_data(G_OBJECT(url_entry), "web_view");
    if (!WEBKIT_IS_WEB_VIEW(web_view)) {
        g_warning("[AUTOCLICK] Cannot find valid web_view");
        return;
    }

    // Stop any existing sequence
    if (autoclick_timeout_id != 0) {
        g_source_remove(autoclick_timeout_id);
        autoclick_timeout_id = 0;
    }

    autoclick_web_view   = web_view;
    autoclick_url_entry  = url_entry;
    autoclick_current_index = 0;

    // Load first page immediately
    autoclick_next_page(url_entry);

    // Then schedule the rest (adjust seconds to taste: 4 sec recommended)
    autoclick_timeout_id = g_timeout_add_seconds(4, autoclick_next_page, url_entry);

    g_print("[AUTOCLICK] Sequence started\n");
}

// ──────────────────────────────────────────────
// Single bookmark clicked
// ──────────────────────────────────────────────
void on_menu_item_clicked(GtkMenuItem *menu_item, gpointer user_data)
{
    const gchar *url = (const gchar *)user_data;
    GtkEntry *entry = g_object_get_data(G_OBJECT(menu_item), "url_entry");

    WebKitWebView *web_view = g_object_get_data(G_OBJECT(entry), "web_view");
    if (WEBKIT_IS_WEB_VIEW(web_view)) {
        load_page(web_view, url);
        gtk_entry_set_text(entry, url);

        // Optional: connect load-finished → auto-follow (if not already connected globally)
        // In your current design it's better to connect it once in main or url_manager
    }
}

// ──────────────────────────────────────────────
// Creates the Bookmark submenu (only bookmarks — no AutoClick here)
// ──────────────────────────────────────────────
GtkWidget* add_bookmark_menu(GtkEntry *url_entry)
{
    GtkWidget *bookmark_menu = gtk_menu_new();

    // Helper macro to reduce repetition
    #define ADD_BOOKMARK(label, url) do { \
        GtkWidget *item = gtk_menu_item_new_with_label(label); \
        g_signal_connect_data(item, "activate", G_CALLBACK(on_menu_item_clicked), \
                              (gpointer)(url), NULL, 0); \
        g_object_set_data(G_OBJECT(item), "url_entry", url_entry); \
        gtk_menu_shell_append(GTK_MENU_SHELL(bookmark_menu), item); \
    } while (0)

    ADD_BOOKMARK("Start Page",      START_PAGE);
    ADD_BOOKMARK("API Page",        API_PAGE);
    ADD_BOOKMARK("BianQue",         BIANQUE);
    ADD_BOOKMARK("Circuit Analysis",CIRCUIT_ANALYSIS);
    ADD_BOOKMARK("Circuit Designer",CIRCUIT_DESIGNER);
    ADD_BOOKMARK("Emergency Lights",LIGHTS);
    ADD_BOOKMARK("ESP32 Master",    ESP32_MASTER);
    ADD_BOOKMARK("Fashion Model",   FASHION);
    ADD_BOOKMARK("JuYuan Framework",JY_FRAME);
    ADD_BOOKMARK("JuYuan Generator",JY_GENERATOR);
    ADD_BOOKMARK("JuYuan IOT",      JY_IOT);
    ADD_BOOKMARK("JuYuan Quartz",   JY_QUARTZ);
    ADD_BOOKMARK("JuYuan System",   JY_SYSTEM);
    ADD_BOOKMARK("Kotlin Master",   KOTIN_MASTER);
    ADD_BOOKMARK("NorthAmericaNews",NA_NEWS);
    ADD_BOOKMARK("Opencart Master", OPENCART_MASTER);
    ADD_BOOKMARK("PolkadotJS AI",   POKADOTJS_AI);
    ADD_BOOKMARK("Python Yoda",     PYTHON_YODA);
    ADD_BOOKMARK("Rocky Linux",     ROCKYLINUX_PAGE);
    ADD_BOOKMARK("RuoYi",           RUOYI);
    ADD_BOOKMARK("RuoYi IOT",       RY_IOT);
    ADD_BOOKMARK("Rust Master",     RUST_MASTER);
    ADD_BOOKMARK("SDKMAN",          SDK);
    ADD_BOOKMARK("Shell Script",    SHELL);
    ADD_BOOKMARK("Spring Boot",     SPRINGBOOT);
    ADD_BOOKMARK("Story Universe",  STORY_UNIVERSE);
    ADD_BOOKMARK("SVG Icon Designer",SVG_ICON_DESIGNER);
    ADD_BOOKMARK("Tesla Chinese",   TESLA_CHINESE);
    ADD_BOOKMARK("Yi Jing",         YIJING);

    #undef ADD_BOOKMARK

    GtkWidget *bookmark_menu_item = gtk_menu_item_new_with_label("Bookmark");
    gtk_menu_item_set_submenu(GTK_MENU_ITEM(bookmark_menu_item), bookmark_menu);

    return bookmark_menu_item;
}