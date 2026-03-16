#include "menu_bookmark_poe.h"
#include "auto_follow.h"

static gboolean delayed_inject(gpointer user_data)
{
    WebKitWebView *web_view = WEBKIT_WEB_VIEW(user_data);

    if (!WEBKIT_IS_WEB_VIEW(web_view)) {
        return G_SOURCE_REMOVE;
    }

    inject_auto_follow_script(web_view);

    // Do not repeat
    return G_SOURCE_REMOVE;
}

static void on_load_finished(WebKitWebView *web_view,
                             WebKitLoadEvent load_event,  // ← value, not pointer!
                             gpointer user_data)
{
    g_print("[MENU BOOKMARK] inside on_load_finished!\n");

    if (!WEBKIT_IS_WEB_VIEW(web_view)) {
        g_print("[MENU BOOKMARK] web_view invalid — exiting\n");
        return;
    }

    g_print("[MENU BOOKMARK] load_event value = %d\n", (int)load_event);
    // don't use pointer of load_event, it will crash
    // it is enum, compare it directly
    if (load_event == WEBKIT_LOAD_FINISHED) {
        g_print("[MENU BOOKMARK] WEBKIT_LOAD_FINISHED — scheduling injection\n");
        g_timeout_add(100, delayed_inject, web_view);

        g_signal_handlers_disconnect_by_func(web_view, on_load_finished, NULL);
        g_print("[MENU BOOKMARK] handler disconnected\n");
    }

    g_print("[MENU BOOKMARK] on_load_finished exit\n");
}

void on_menu_item_clicked(GtkMenuItem *menu_item, gpointer user_data) {
    const gchar *url = user_data; // Get the URL from user data
    GtkEntry *entry = GTK_ENTRY(g_object_get_data(G_OBJECT(menu_item), "url_entry"));
    
    // Retrieve the web view from the entry's user data
    WebKitWebView *web_view = g_object_get_data(G_OBJECT(entry), "web_view");
    if (WEBKIT_IS_WEB_VIEW(web_view)) {
        load_page(web_view, url);
        
        // Update the URL entry with the new URL
        gtk_entry_set_text(entry, url);

        // Auto-follow for Rocky Linux and the additional bots
        if (g_strcmp0(url, ROCKYLINUX_PAGE) == 0 ||
            g_strcmp0(url, CIRCUIT_ANALYSIS) == 0 ||
            g_strcmp0(url, CIRCUIT_DESIGNER) == 0 ||
            g_strcmp0(url, ESP32_MASTER) == 0 ||
            g_strcmp0(url, KOTIN_MASTER) == 0 ||
            g_strcmp0(url, NA_NEWS) == 0 ||
            g_strcmp0(url, OPENCART_MASTER) == 0 ||
            g_strcmp0(url, POKADOTJS_AI) == 0 ||
            g_strcmp0(url, PYTHON_YODA) == 0 ||
            g_strcmp0(url, RUST_MASTER) == 0 ||
            g_strcmp0(url, STORY_UNIVERSE) == 0 ||
            g_strcmp0(url, SVG_ICON_DESIGNER) == 0 ||
            g_strcmp0(url, TESLA_CHINESE) == 0 ||
            g_strcmp0(url, BIANQUE) == 0 ||
            g_strcmp0(url, RY_IOT) == 0 ||
            g_strcmp0(url, JY_FRAME) == 0 ||
            g_strcmp0(url, JY_GENERATOR) == 0 ||
            g_strcmp0(url, JY_IOT) == 0 ||
            g_strcmp0(url, JY_QUARTZ) == 0 ||
            g_strcmp0(url, JY_SYSTEM) == 0 ||
            g_strcmp0(url, RUOYI) == 0 ||
            g_strcmp0(url, YIJING) == 0 ||
            g_strcmp0(url, LIGHTS) == 0 ||
            g_strcmp0(url, SDK) == 0 ||
            g_strcmp0(url, SPRINGBOOT) == 0 ||
            g_strcmp0(url, SHELL) == 0 ||
            g_strcmp0(url, FASHION) == 0 ) {
            g_signal_connect(web_view,
                             "load-changed",
                             G_CALLBACK(on_load_finished),
                             NULL);
        }
    } else {
        g_warning("Invalid WebKitWebView.");
    }
}

GtkWidget* add_bookmark_menu(GtkEntry *url_entry) {
    GtkWidget *bookmark_menu = gtk_menu_new();
    GtkWidget *menu_item_start = gtk_menu_item_new_with_label("Start Page");
    GtkWidget *menu_item_api = gtk_menu_item_new_with_label("API Page");
    GtkWidget *menu_item_circuit_analysis = gtk_menu_item_new_with_label("Circuit AI Designer");
    GtkWidget *menu_item_circuit_designer = gtk_menu_item_new_with_label("Circuit Analysis AI");
    GtkWidget *menu_item_esp32 = gtk_menu_item_new_with_label("ESP32 Master");
    GtkWidget *menu_item_kotlin_master = gtk_menu_item_new_with_label("Kotlin Master AI");
    GtkWidget *menu_item_na_news = gtk_menu_item_new_with_label("North America News");
    GtkWidget *menu_item_opencart = gtk_menu_item_new_with_label("Opencart Master");
    GtkWidget *menu_item_polkadot = gtk_menu_item_new_with_label("PolkadotJS AI");
    GtkWidget *menu_item_python_yoda = gtk_menu_item_new_with_label("Python Master Yoda");
    GtkWidget *menu_item_rocky_linux = gtk_menu_item_new_with_label("Rocky Linux");
    GtkWidget *menu_item_rust_master = gtk_menu_item_new_with_label("Rust Master AI");
    GtkWidget *menu_item_story_universe = gtk_menu_item_new_with_label("Story Universe");
    GtkWidget *menu_item_svg_icon_designer = gtk_menu_item_new_with_label("SVG icon designer");
    GtkWidget *menu_item_tesla_chinese = gtk_menu_item_new_with_label("Testla Chinese");
    GtkWidget *menu_item_bianque = gtk_menu_item_new_with_label("Bian Que");
    GtkWidget *menu_item_ry_iot = gtk_menu_item_new_with_label("RuoYi IOT");
    GtkWidget *menu_item_jy_frame = gtk_menu_item_new_with_label("JuYuan Framework");
    GtkWidget *menu_item_jy_generator = gtk_menu_item_new_with_label("JuYuan Generator");
    GtkWidget *menu_item_jy_iot = gtk_menu_item_new_with_label("JuYuan IOT");
    GtkWidget *menu_item_jy_quartz = gtk_menu_item_new_with_label("JuYuan Quartz");
    GtkWidget *menu_item_jy_system = gtk_menu_item_new_with_label("JuYuan System");
    GtkWidget *menu_item_ruoyi = gtk_menu_item_new_with_label("RuoYi 4.8.3");
    GtkWidget *menu_item_yijing = gtk_menu_item_new_with_label("Yi Jing");
    GtkWidget *menu_item_lights = gtk_menu_item_new_with_label("Emergency Lightings");
    GtkWidget *menu_item_sdk = gtk_menu_item_new_with_label("SDKMan");
    GtkWidget *menu_item_springboot = gtk_menu_item_new_with_label("Springboot");
    GtkWidget *menu_item_shell = gtk_menu_item_new_with_label("Shell Script");
    GtkWidget *menu_item_fashion = gtk_menu_item_new_with_label("Fashion Model Analysis");

    // Set user data for menu items
    g_object_set_data(G_OBJECT(menu_item_start), "url_entry", url_entry);
    g_object_set_data(G_OBJECT(menu_item_api), "url_entry", url_entry);
    g_object_set_data(G_OBJECT(menu_item_circuit_analysis), "url_entry", url_entry);
    g_object_set_data(G_OBJECT(menu_item_circuit_designer), "url_entry", url_entry);
    g_object_set_data(G_OBJECT(menu_item_esp32), "url_entry", url_entry);
    g_object_set_data(G_OBJECT(menu_item_kotlin_master), "url_entry", url_entry);
    g_object_set_data(G_OBJECT(menu_item_na_news), "url_entry", url_entry);
    g_object_set_data(G_OBJECT(menu_item_opencart), "url_entry", url_entry);
    g_object_set_data(G_OBJECT(menu_item_polkadot), "url_entry", url_entry);
    g_object_set_data(G_OBJECT(menu_item_python_yoda), "url_entry", url_entry);
    g_object_set_data(G_OBJECT(menu_item_rocky_linux), "url_entry", url_entry);
    g_object_set_data(G_OBJECT(menu_item_rust_master), "url_entry", url_entry);
    g_object_set_data(G_OBJECT(menu_item_story_universe), "url_entry", url_entry);
    g_object_set_data(G_OBJECT(menu_item_svg_icon_designer), "url_entry", url_entry);
    g_object_set_data(G_OBJECT(menu_item_tesla_chinese), "url_entry", url_entry);
    g_object_set_data(G_OBJECT(menu_item_bianque), "url_entry", url_entry);
    g_object_set_data(G_OBJECT(menu_item_ry_iot), "url_entry", url_entry);
    g_object_set_data(G_OBJECT(menu_item_jy_frame), "url_entry", url_entry);
    g_object_set_data(G_OBJECT(menu_item_jy_generator), "url_entry", url_entry);
    g_object_set_data(G_OBJECT(menu_item_jy_iot), "url_entry", url_entry);
    g_object_set_data(G_OBJECT(menu_item_jy_quartz), "url_entry", url_entry);
    g_object_set_data(G_OBJECT(menu_item_jy_system), "url_entry", url_entry);
    g_object_set_data(G_OBJECT(menu_item_ruoyi), "url_entry", url_entry);
    g_object_set_data(G_OBJECT(menu_item_yijing), "url_entry", url_entry);
    g_object_set_data(G_OBJECT(menu_item_lights), "url_entry", url_entry);
    g_object_set_data(G_OBJECT(menu_item_sdk), "url_entry", url_entry);
    g_object_set_data(G_OBJECT(menu_item_springboot), "url_entry", url_entry);
    g_object_set_data(G_OBJECT(menu_item_shell), "url_entry", url_entry);
    g_object_set_data(G_OBJECT(menu_item_fashion), "url_entry", url_entry);
    
    g_signal_connect_data(menu_item_start, "activate", G_CALLBACK(on_menu_item_clicked), (gpointer)START_PAGE, NULL, 0);
    g_signal_connect_data(menu_item_api, "activate", G_CALLBACK(on_menu_item_clicked), (gpointer)API_PAGE, NULL, 0);
    g_signal_connect_data(menu_item_circuit_analysis, "activate", G_CALLBACK(on_menu_item_clicked), (gpointer)CIRCUIT_ANALYSIS, NULL, 0);
    g_signal_connect_data(menu_item_circuit_designer, "activate", G_CALLBACK(on_menu_item_clicked), (gpointer)CIRCUIT_DESIGNER, NULL, 0);
    g_signal_connect_data(menu_item_esp32, "activate", G_CALLBACK(on_menu_item_clicked), (gpointer)ESP32_MASTER, NULL, 0);
    g_signal_connect_data(menu_item_kotlin_master, "activate", G_CALLBACK(on_menu_item_clicked), (gpointer)KOTIN_MASTER, NULL, 0);
    g_signal_connect_data(menu_item_na_news, "activate", G_CALLBACK(on_menu_item_clicked), (gpointer)NA_NEWS, NULL, 0);
    g_signal_connect_data(menu_item_opencart, "activate", G_CALLBACK(on_menu_item_clicked), (gpointer)OPENCART_MASTER, NULL, 0);
    g_signal_connect_data(menu_item_polkadot, "activate", G_CALLBACK(on_menu_item_clicked), (gpointer)POKADOTJS_AI, NULL, 0);
    g_signal_connect_data(menu_item_python_yoda, "activate", G_CALLBACK(on_menu_item_clicked), (gpointer)PYTHON_YODA, NULL, 0);
    g_signal_connect_data(menu_item_rocky_linux, "activate", G_CALLBACK(on_menu_item_clicked), (gpointer)ROCKYLINUX_PAGE, NULL, 0 );
    g_signal_connect_data(menu_item_rust_master, "activate", G_CALLBACK(on_menu_item_clicked), (gpointer)RUST_MASTER, NULL, 0 );
    g_signal_connect_data(menu_item_story_universe, "activate", G_CALLBACK(on_menu_item_clicked), (gpointer)STORY_UNIVERSE, NULL, 0 );
    g_signal_connect_data(menu_item_svg_icon_designer, "activate", G_CALLBACK(on_menu_item_clicked), (gpointer)SVG_ICON_DESIGNER, NULL, 0 );
    g_signal_connect_data(menu_item_tesla_chinese, "activate", G_CALLBACK(on_menu_item_clicked), (gpointer)TESLA_CHINESE, NULL, 0 );
    g_signal_connect_data(menu_item_bianque, "activate", G_CALLBACK(on_menu_item_clicked), (gpointer)BIANQUE, NULL, 0 );
    g_signal_connect_data(menu_item_ry_iot, "activate", G_CALLBACK(on_menu_item_clicked), (gpointer)RY_IOT, NULL, 0 );
    g_signal_connect_data(menu_item_jy_frame, "activate", G_CALLBACK(on_menu_item_clicked), (gpointer)JY_FRAME, NULL, 0 );
    g_signal_connect_data(menu_item_jy_generator, "activate", G_CALLBACK(on_menu_item_clicked), (gpointer)JY_GENERATOR, NULL, 0 );
    g_signal_connect_data(menu_item_jy_iot, "activate", G_CALLBACK(on_menu_item_clicked), (gpointer)JY_IOT, NULL, 0 );
    g_signal_connect_data(menu_item_jy_quartz, "activate", G_CALLBACK(on_menu_item_clicked), (gpointer)JY_QUARTZ, NULL, 0 );
    g_signal_connect_data(menu_item_jy_system, "activate", G_CALLBACK(on_menu_item_clicked), (gpointer)JY_SYSTEM, NULL, 0 );
    g_signal_connect_data(menu_item_ruoyi, "activate", G_CALLBACK(on_menu_item_clicked), (gpointer)RUOYI, NULL, 0 );
    g_signal_connect_data(menu_item_yijing, "activate", G_CALLBACK(on_menu_item_clicked), (gpointer)YIJING, NULL, 0 );
    g_signal_connect_data(menu_item_lights, "activate", G_CALLBACK(on_menu_item_clicked), (gpointer)LIGHTS, NULL, 0 );
    g_signal_connect_data(menu_item_sdk, "activate", G_CALLBACK(on_menu_item_clicked), (gpointer)SDK, NULL, 0 );
    g_signal_connect_data(menu_item_springboot, "activate", G_CALLBACK(on_menu_item_clicked), (gpointer)SPRINGBOOT, NULL, 0 );
    g_signal_connect_data(menu_item_shell, "activate", G_CALLBACK(on_menu_item_clicked), (gpointer)SHELL, NULL, 0 );
    g_signal_connect_data(menu_item_fashion, "activate", G_CALLBACK(on_menu_item_clicked), (gpointer)FASHION, NULL, 0 );

    // Add menu items to the bookmark menu
    gtk_menu_shell_append(GTK_MENU_SHELL(bookmark_menu), menu_item_start);
    gtk_menu_shell_append(GTK_MENU_SHELL(bookmark_menu), menu_item_api);
    gtk_menu_shell_append(GTK_MENU_SHELL(bookmark_menu), menu_item_bianque);
    gtk_menu_shell_append(GTK_MENU_SHELL(bookmark_menu), menu_item_circuit_analysis);
    gtk_menu_shell_append(GTK_MENU_SHELL(bookmark_menu), menu_item_circuit_designer);
    gtk_menu_shell_append(GTK_MENU_SHELL(bookmark_menu), menu_item_lights);
    gtk_menu_shell_append(GTK_MENU_SHELL(bookmark_menu), menu_item_esp32);
    gtk_menu_shell_append(GTK_MENU_SHELL(bookmark_menu), menu_item_fashion);
    gtk_menu_shell_append(GTK_MENU_SHELL(bookmark_menu), menu_item_jy_frame);
    gtk_menu_shell_append(GTK_MENU_SHELL(bookmark_menu), menu_item_jy_generator);
    gtk_menu_shell_append(GTK_MENU_SHELL(bookmark_menu), menu_item_jy_iot);
    gtk_menu_shell_append(GTK_MENU_SHELL(bookmark_menu), menu_item_jy_quartz);
    gtk_menu_shell_append(GTK_MENU_SHELL(bookmark_menu), menu_item_jy_system);
    gtk_menu_shell_append(GTK_MENU_SHELL(bookmark_menu), menu_item_kotlin_master);
    gtk_menu_shell_append(GTK_MENU_SHELL(bookmark_menu), menu_item_na_news);
    gtk_menu_shell_append(GTK_MENU_SHELL(bookmark_menu), menu_item_opencart);
    gtk_menu_shell_append(GTK_MENU_SHELL(bookmark_menu), menu_item_polkadot);
    gtk_menu_shell_append(GTK_MENU_SHELL(bookmark_menu), menu_item_python_yoda);
    gtk_menu_shell_append(GTK_MENU_SHELL(bookmark_menu), menu_item_rocky_linux);
    gtk_menu_shell_append(GTK_MENU_SHELL(bookmark_menu), menu_item_ruoyi);
    gtk_menu_shell_append(GTK_MENU_SHELL(bookmark_menu), menu_item_ry_iot);
    gtk_menu_shell_append(GTK_MENU_SHELL(bookmark_menu), menu_item_rust_master);
    gtk_menu_shell_append(GTK_MENU_SHELL(bookmark_menu), menu_item_sdk);
    gtk_menu_shell_append(GTK_MENU_SHELL(bookmark_menu), menu_item_shell);
    gtk_menu_shell_append(GTK_MENU_SHELL(bookmark_menu), menu_item_springboot);
    gtk_menu_shell_append(GTK_MENU_SHELL(bookmark_menu), menu_item_story_universe);
    gtk_menu_shell_append(GTK_MENU_SHELL(bookmark_menu), menu_item_svg_icon_designer);
    gtk_menu_shell_append(GTK_MENU_SHELL(bookmark_menu), menu_item_tesla_chinese);
    gtk_menu_shell_append(GTK_MENU_SHELL(bookmark_menu), menu_item_yijing);

    // Create a menu item for the bookmark menu
    GtkWidget *bookmark_menu_item = gtk_menu_item_new_with_label("Bookmark");
    gtk_menu_item_set_submenu(GTK_MENU_ITEM(bookmark_menu_item), bookmark_menu);

    return bookmark_menu_item; // Return the menu item
}
