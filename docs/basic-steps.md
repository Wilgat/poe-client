### Steps to Create a GNOME Application for POE

1. **Create Project Directory**
   - Set up a directory structure for your project:
     ```bash
     mkdir -p poe-client/src
     cd poe-client
     ```

2. **Write the project.ini**
   Create the project settings file `project.ini` in the project root:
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

3. **Write the Application Code**
   Create the necessary C files in the `src/main/c` directory as outlined below.

   **Create `project.h`**:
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

   **Create `cookies.h`**:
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

   **Create `cookies.c`**:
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

   **Create `main.c`**:
   ```c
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

4. **Create the `build.sh` Script**
   - Add the following `build.sh` script in the root of your project directory:
     ```bash
#!/bin/sh

. ./project.sh || { echo "Failed to source project.sh"; exit 1; }

simplebuild() {
  rm -rf $BUILD
  mkdir -p $BUILD_DEBUG
  if [ -z "$REQUIRED_LIBS" ]; then
    gcc $SRC_C/main.c $SRC_C/cookies.c -o $BUILD_DEBUG/$PRJ
  else 
    gcc $SRC_C/main.c $SRC_C/cookies.c -o $BUILD_DEBUG/$PRJ `pkg-config --cflags --libs $REQUIRED_LIBS`
  fi
  if [ -f $BUILD_DEBUG/$PRJ ]; then
    printf "The program compiled successfully. Please run by typing $BUILD_DEBUG/$PRJ\n"
  fi
}

simpleclean() {
  echo "Cleaning up generated files ...."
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

  if [ ! -z "$SRC_C" ]; then
    rm -rf $SRC_C/.deps
    rm -rf $SRC_C/Makefile.am
    rm -rf $SRC_C/.dirstamp
    rm -rf $SRC_C/*.o
    rm -f $SRC_C/Makefile.in
  fi
  if [ ! -z $PRJ ]; then 
    rm -rf $PRJ
  fi
  rm -rf build

  # Remove target directory if it exists
  if [ -d "$BUILD" ]; then
      echo "Removing target directory..."
      rm -rf $BUILD
  fi

  echo "Cleanup completed."
}

gnumake() {
  autoreconf --install
  
  $(pwd)/configure
  make
  if [ -f ./$PRJ ]; then 
    mkdir -p $BUILD_DEBUG
    mv $PRJ $BUILD_DEBUG
    if [ -f $BUILD_DEBUG/$PRJ ]; then
      printf "The program compiled successfully. Please run by typing $BUILD_DEBUG/$PRJ\n"
    fi
  fi
}

gradlemake() {
  gradle build
}

antbuild() {
  ant build
}

main() {
  if [ -z "$1" ] || [ "$1" = "build" ]; then 
    simplebuild
  elif [ "clean" = "$1" ]; then
    simpleclean
  elif [ "make" = "$1" ]; then
    gnumake
  elif [ "gradle" = "$1" ]; then
    gradlemake
  elif [ "ant" = "$1" ]; then
    antbuild
  fi
}

main "$1"
     ```

5. **Run the Build Script**
   - Make the script executable and run it:
     ```bash
     chmod +x build.sh
     ./build.sh
     ```

6. **Execute the Application**
   - After the build succeeds, run your application:
     ```bash
     target/poe-client
     ```

### Conclusion

You now have a GNOME application that opens POE using WebKitGTK. The `build.sh` script automates the installation of necessary dependencies and builds the application.