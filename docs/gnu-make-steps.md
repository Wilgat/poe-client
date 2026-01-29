# Steps to Create a GNOME Application for POE Using Autotools

## Introduction
This guide provides a comprehensive walkthrough for creating a GNOME application that serves as a viewer for POE. Utilizing Autotools, you will set up the project structure, write the necessary code, and configure the build system.

## 1. Create Project Directory Structure
Begin by creating the main directory for your project and the necessary subdirectories:
```bash
mkdir -p poe-client/src/main/c
cd poe-client
```

## 2. Write the Project Configuration
Create the project settings file `project.ini` in the project root with the following content:
```
PRJ=poe-client
SRC=src
BUILD=target
VERSION=1.0
AUTHOR=july.wong@gmail.com
REQUIRED_PACKAGES=build-essential libwebkit2gtk-4.1-dev 
AVOIDED_PACKAGES=
LIB_VERSIONS=gtk+-3.0 webkit2gtk-4.1
```

## 3. Write the Application Code
Create the necessary C files in the `src/main/c` directory as outlined below.

### Create `project.h`
Create a header file named `project.h`:
```c
// project.h
#ifndef PROJECT_H
#define PROJECT_H

#define PROJECT_ID "poe-client"
#define PROJECT_NAME "POE Client"
#define VERSION_MAJOR 0
#define VERSION_MINOR 0
#define VERSION_PATCH 1
#define START_PAGE "https://youtube.com"

// Define the persistence storage path relative to the home directory
#define PERSISTENCE_STORAGE_PATH ".app/" PROJECT_ID "/cookies"

#endif // PROJECT_H
```

### Create `cookies.h`
Create a header file named `cookies.h`:
```c
// cookies.h
#ifndef COOKIES_H
#define COOKIES_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include <errno.h> // Include errno for error handling

void create_directories(const char *path);
void initialize_cookie_storage(char* full_storage_path);
void test_cookie_storage(char* full_storage_path);

#endif // COOKIES_H
```

### Create `cookies.c`
Create the implementation file named `cookies.c`:
```c
// cookies.c
#include "project.h"
#include "cookies.h"

void create_directories(const char *path) {
    char *temp_path = strdup(path);
    char *dir = strtok(temp_path, "/");
    char full_path[1024] = "/";

    while (dir != NULL) {
        strcat(full_path, dir);
        strcat(full_path, "/");

        if (mkdir(full_path, 0700) && errno != EEXIST) {
            perror("mkdir");
            free(temp_path);
            return;
        }
        dir = strtok(NULL, "/");
    }

    free(temp_path);
}

void initialize_cookie_storage(char *full_storage_path) {
    const char *home = getenv("HOME");
    if (home == NULL) {
        fprintf(stderr, "HOME environment variable not set.\n");
        return;
    }

    snprintf(full_storage_path, 1024, "%s/%s", home, PERSISTENCE_STORAGE_PATH);
    create_directories(full_storage_path);
}

void test_cookie_storage(char *full_storage_path) {
    initialize_cookie_storage(full_storage_path);
    printf("Cookie storage initialized at: %s\n", full_storage_path);
}
```

### Create `main.c`
Create the main application file named `main.c`:
```c
// main.c
#include <gtk/gtk.h>
#include <webkit2/webkit2.h>
#include "cookies.h"
#include "project.h"

int main(int argc, char *argv[]) {
    char full_storage_path[1024];
    char cookie_path[1039];

    gtk_init(&argc, &argv);
    test_cookie_storage(full_storage_path);
    snprintf(cookie_path, 1039, "%s/cookies.sqlite", full_storage_path);

    GtkWidget *window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(window), PROJECT_NAME);
    gtk_window_set_default_size(GTK_WINDOW(window), 800, 600);

    g_signal_connect(window, "destroy", G_CALLBACK(gtk_main_quit), NULL);

    WebKitWebContext *web_context = webkit_web_context_new();
    WebKitCookieManager *cookie_manager = webkit_web_context_get_cookie_manager(web_context);
    webkit_cookie_manager_set_persistent_storage(cookie_manager, cookie_path, WEBKIT_COOKIE_PERSISTENT_STORAGE_SQLITE);

    WebKitWebView *web_view = WEBKIT_WEB_VIEW(webkit_web_view_new_with_context(web_context));
    webkit_web_view_load_uri(web_view, START_PAGE);

    gtk_container_add(GTK_CONTAINER(window), GTK_WIDGET(web_view));
    gtk_widget_show_all(window);
    gtk_main();

    return 0;
}
```

## 4. Create Configuration Files
### Create `configure.ac`
In the project root, create a file named `configure.ac`:
```m4
AC_INIT([poe-client], [1.0], [july.wong@gmail.com])
AM_INIT_AUTOMAKE([-Wall -Werror foreign subdir-objects])
AC_PROG_CC
PKG_CHECK_MODULES([GTK], [gtk+-3.0 webkit2gtk-4.1])
AC_SUBST([GTK_CFLAGS])
AC_SUBST([GTK_LIBS])
AC_CONFIG_FILES([Makefile])
AC_OUTPUT
```

### Create `Makefile.am` (Root)
In the project root, create a `Makefile.am`:
```makefile
bin_PROGRAMS = poe-client
youtube_viewer_SOURCES = src/main/c/cookies.c src/main/c/main.c
youtube_viewer_CFLAGS = $(GTK_CFLAGS)
youtube_viewer_LDADD = $(GTK_LIBS)
```

### Create `Makefile.am` (Source Directory)
In the `src/main/c` directory, create a `Makefile.am`:
```makefile
youtube_viewer_SOURCES += cookies.c main.c
```

## 5. Build the Application
To build your application, execute the following commands:
```bash
autoreconf --install
./configure
make
mkdir -p build/exe/debug
mv poe-client build/exe/debug
```

## 6. Execute the Application
After successful compilation, run your application with:
```bash
./build/exe/debug/poe-client
```

## 7. Clean Up
To remove generated files, execute:
```bash
rm -rf autom4te.cache
rm -f aclocal.m4
rm -rf compile
rm -rf configure~
rm -f configure
rm -f config.log
rm -f config.status
rm -rf depcomp
rm -rf install-sh
rm -f Makefile.in
rm -rf depcomp
rm -f Makefile
rm -f Makefile.am
rm -rf missing

if [ -d "src/main/c" ]; then
    rm -rf src/main/c/.deps
    rm -f src/main/c/Makefile.am
    rm -rf src/main/c/.dirstamp
    rm -f src/main/c/*.o
    rm -f src/main/c/Makefile.in
fi

rm -rf build
```

## Conclusion
You now have a GNOME application that opens POE using `autoreconf` and `make`. The provided scripts facilitate building and cleaning up generated files and directories, enhancing project management efficiency.