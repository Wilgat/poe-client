Here are the updated steps to create a GNOME application for POE using Gradle, including the installation of Gradle via SDKMAN.

# Design Requirements for the GNOME POE Application

## Overview
The goal of this project is to create a GNOME application that serves as a simple viewer for POE, using C as the programming language and Gradle as the build automation tool. This section discusses the design requirements, including folder structure, file breakdowns, usage of header files, and the Gradle build script structure.

## Suggested Folder Structure
To maintain an organized project structure, the following folder layout is recommended:

```
poe-client/
├── src/
│   └── main/
│       └── c/
│           ├── cookies.c
│           ├── cookies.h
│           ├── main.c
│           └── project.h
├── target/
├── project.ini
└── build.gradle
```

## File Breakdown

### `main.c`
The `main.c` file serves as the entry point for the application. Key functionalities include:
- **Initialization**: Setting up the GTK library and creating the main application window.
- **Web View**: Loading the POE homepage using `WebKitWebView`.
- **Cookie Management**: Integrating the cookie management system to handle user data.

### `cookies.c`
The `cookies.c` file handles the creation and management of directories necessary for storing cookies:
- **Directory Creation**: The `create_directories` function checks and creates necessary directories for cookie storage.
- **Storage Initialization**: The `initialize_cookie_storage` function sets the path for cookies and ensures the required directories exist.

### Use of `cookies.h`
The `cookies.h` header file simplifies `cookies.c` by providing function prototypes and including necessary libraries, enhancing modularity and readability.

### Use of `project.h`
The `project.h` file centralizes the management of variables such as project ID, name, and storage paths. This approach allows for easier updates and maintenance.

## Gradle Build Script Structure

The `build.gradle` file defines the build process and contains several tasks to automate different aspects of building the application. Below is a summary of the key sections and tasks:

### Key Sections

- **Project Configuration**: 
  - Sets up project variables, including project name, source directories, and library versions.
  
- **Command Execution**: 
  - Defines a function to run shell commands and capture their output.
  
- **Dependency Installation**: 
  - Creates a task to generate a shell script for installing necessary packages.
  
- **File Generation**: 
  - Tasks to generate `configure.ac` and `Makefile.am`, configuring them based on project requirements.
  
- **Traditional Build Process**: 
  - A task to run the `autoreconf`, `configure`, and `make` commands, moving the generated files to a designated directory.
  
- **Cleanup Tasks**: 
  - Tasks for cleaning up generated files and directories, including a comprehensive clean-all script.
  
- **Custom Run Task**: 
  - Defines how to execute the built binary.

### Explanation of Gradle Tasks

1. **loadPropertiesFromIni**: 
   - A function to load project properties from the `project.ini` file, making it easier to manage configuration settings.

2. **listSources**: 
   - A task to list all C source files in the `src/main/c` directory, helping verify that the expected files are present.

3. **installDependencies**: 
   - Generates a shell script (`project.sh`) to install required packages. It checks for required and avoided packages, ensuring that the necessary libraries are installed on the system.

4. **generateConfigureAc**: 
   - Creates the `configure.ac` file, which is essential for setting up the build environment. It checks for the presence of GTK libraries and prepares necessary configurations.

5. **generateMakefileAm**: 
   - Generates the `Makefile.am` file needed for the build process. It gathers source files and prepares build rules based on the project configuration.

6. **make**: 
   - Executes the traditional build process by running `autoreconf`, `configure`, and `make`, and moves the generated executable to the designated output directory.

7. **clean**: 
   - A task that cleans up generated files and directories, ensuring that the build environment is reset for future builds.

8. **run**: 
   - A custom task to run the built binary, making it easy to launch the application after it has been compiled.

### Steps to Create a GNOME Application for POE Using Gradle 8.14.3

1. **Install SDKMAN and Java**:
   First, install SDKMAN to manage Java versions:
   ```bash
   curl -fsSL https://get.sdkman.io | bash
   source ~/.bashrc
   sdk install java 24.ea.36-opengra
   ```

2. **Verify Installation**:
   Ensure that the correct version of Java is installed:
   ```bash
   java -version
   ```

   You should see Java version 24.

3. **Create Project Directory Structure**:
   Create the necessary directories for your project:
   ```bash
   mkdir -p poe-client/src/main/c
   cd poe-client
   ```

4. **Write the Application Code**:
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

5. **Create the `project.ini` File**:
   Create a `project.ini` file in the project root with the following content:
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

6. **Create the `build.gradle` File**:
   Create a `build.gradle` file in the project root, using the provided Gradle configuration.

```
/*
 * There is currently no "C application" plugin, so this build uses the "C++ application" plugin
 * and then reconfigures it to build C instead. Later versions of Gradle will add a "C application" plugin.
 */

plugins {
    id 'cpp-application'
}

/* 
Summary of Key Sections:

Project Configuration: 
  Sets up project variables, including project name, source directories, and library versions.

Command Execution: 
  Defines a function to run shell commands and capture their output.

Dependency Installation: 
  Creates a task to generate a shell script for installing necessary packages.

File Generation: 
  Tasks to generate configure.ac and Makefile.am, configuring them based on project requirements.

Traditional Build Process: 
  A task to run the autoreconf, configure, and make commands, moving the generated files to a designated directory.

Cleanup Tasks: 
  Tasks for cleaning up generated files and directories, including a comprehensive clean-all script.

Custom Run Task: 
  Defines how to execute the built binary.

*/

// Load project properties from project.ini
def loadPropertiesFromIni(File iniFile) {
    def props = new Properties()
    iniFile.withInputStream { stream ->
        props.load(stream)
    }
    return props
}

// Define properties file
def iniFile = file("${projectDir}/project.ini")
def projectProps = iniFile.exists() ? loadPropertiesFromIni(iniFile) : [:]

// Define project variables from the loaded properties
def PRJ = projectProps['PRJ'] ?: 'poe-client'
def SRC = projectProps['SRC'] ?: 'src'
def BUILD = projectProps['BUILD'] ?: 'build'
def VERSION = projectProps['VERSION'] ?: '1.0'
def AUTHOR = projectProps['AUTHOR'] ?: 'july.wong@gmail.com'
def REQUIRED_PACKAGES = projectProps['REQUIRED_PACKAGES'] ?: ''
def AVOIDED_PACKAGES = projectProps['AVOIDED_PACKAGES'] ?: 'streamer1.0-plugins-bad'
def LIB_VERSIONS = (projectProps['LIB_VERSIONS'] ?: 'gtk+-3.0 webkit2gtk-4.1 ').split(' ')
def SRC_C = "${SRC}/main/c"
def BUILD_DEBUG = "${BUILD}/debug"

// Function to execute a shell command and return the output
def runCommand(String command) {
    def process = command.execute()
    process.waitFor()
    return process.text.trim()
}

// Fetch compiler and linker args using pkg-config
def pkgConfigOutput = runCommand("pkg-config --cflags --libs ${LIB_VERSIONS.join(' ')}")
def gccCompilerArgs = ["-x", "c", "-std=c11"] + pkgConfigOutput.split(/ /).findAll { it.startsWith('-I') } + ["-pthread"]
def gccLinkerArgs = ["-Wl,--export-dynamic"] + pkgConfigOutput.split(/ /).findAll { it.startsWith('-l') } + ["-pthread"]

// Application configuration
application {
    binaries.configureEach {
        def compileTask = compileTask.get()
        compileTask.source.from fileTree(dir: SRC_C, include: "**/*.c")
        
        if (toolChain instanceof VisualCpp) {
            compileTask.compilerArgs = ["/TC"]
        } else if (toolChain instanceof GccCompatibleToolChain) {
            compileTask.compilerArgs = gccCompilerArgs
        }
        def linkTask = linkTask.get()
        if (toolChain instanceof GccCompatibleToolChain) {

            def buildDebugDir = file(BUILD_DEBUG)
            if (!buildDebugDir.exists()) {
                buildDebugDir.mkdirs()
                println "Created directory: ${BUILD_DEBUG}"
            }
            gccLinkerArgs.addAll(['-o', "${BUILD_DEBUG}/${PRJ}"])
            linkTask.linkerArgs = gccLinkerArgs
        }
    }
}

// Task to list all source files in the src/main/c directory
task listSources {
    doLast {
        println "Listing all source files in ${SRC_C}:"

        // Use fileTree to find all .c files in the directory
        def sourceFiles = fileTree(dir: SRC_C, include: '**/*.c')

        if (sourceFiles.isEmpty()) {
            println "No source files found."
        } else {
            sourceFiles.each { file ->
                println file.name
            }
        }
    }
}

// Task to install required packages
task installDependencies {
    def scriptFile = file("${projectDir}/project.sh")
    doLast {
        // Check if project.sh exists; if not, create it
        if (!scriptFile.exists()) {
            // Join LIB_VERSIONS into a space-separated string for LIBS
            def libs = LIB_VERSIONS.join(' ')

            scriptFile.text = """#!/bin/sh

export PRJ=${PRJ}
export SRC=${SRC}
export SRC_C=\$SRC/main/c
export BUILD=${BUILD}
export BUILD_DEBUG=\$BUILD/exe/debug
# variable name LIB reserved for ./configure 
export REQUIRED_LIBS="${libs}"  # Join LIB_VERSIONS into LIBS

# Array of prerequisite packages
REQUIRED_PACKAGES="${REQUIRED_PACKAGES}"

# Array of avoided packages
#  causes video display problem
AVOIDED_PACKAGES="${AVOIDED_PACKAGES}"

apt_install() {
  RESULT=\$(apt list --installed 2>&1 | grep "\$2")
  if [ -z "\$RESULT" ]; then 
    if [ -z "\$1" ]; then
      sudo apt update
    fi
    sudo apt install -y -qq "\$2"
    echo "1"
  else 
    echo "\$1"
  fi 
}

apt_uninstall() {
  if apt list --installed 2>&1 | grep -q "\$1"; then 
    sudo apt purge --autoremove -y -qq "\$1"
  fi 
}

install() {
  UPD=0
  echo "\$REQUIRED_PACKAGES" | tr ' ' '\\n' | while read -r package; do
    if [ ! -z "\$package" ]; then
      UPD=\$(apt_install \$UPD "\$package")
    fi
  done

  echo "\$AVOIDED_PACKAGES" | tr ' ' '\\n' | while read -r package; do
    if [ ! -z "\$package" ]; then
      apt_uninstall "\$package"
    fi
  done
}

install
"""
            scriptFile.setExecutable(true) // Make it executable
        }

        // Execute the script
        providers.exec { spec ->
            spec.commandLine 'bash', scriptFile.absolutePath
        }.result.get()
    }
    outputs.file(scriptFile)
}

// Task to generate configure.ac
task generateConfigureAc {
    doLast {
        def configureFile = file("${projectDir}/configure.ac")

        // Check if any LIB_VERSIONS contains "gtk"
        boolean hasGTK = LIB_VERSIONS.any { it.contains('gtk') }
        def pkgCheckModulesLine
        def acSubstLines = []

        if (hasGTK) {
            pkgCheckModulesLine = "PKG_CHECK_MODULES([GTK], [${LIB_VERSIONS.join(' ')}])"
            acSubstLines << "AC_SUBST([GTK_CFLAGS])"
            acSubstLines << "AC_SUBST([GTK_LIBS])"
        } else {
            pkgCheckModulesLine = "PKG_CHECK_MODULES([${LIB_VERSIONS.join(' ')}])"
        }

        // Create the configure.ac content
        configureFile.text = """\
AC_INIT([${PRJ}], [${VERSION}], [${AUTHOR}])
AM_INIT_AUTOMAKE([-Wall -Werror foreign subdir-objects])
AC_PROG_CC
${pkgCheckModulesLine}
${acSubstLines.join('\n')}
AC_CONFIG_FILES([Makefile])
AC_OUTPUT
"""

        println "Generated configure.ac"
    }
}

// Task to generate Makefile.am
task generateMakefileAm {
    doLast {
        def makefileFile = file("${projectDir}/Makefile.am")

        // Convert hyphens in PRJ to underscores for variable names
        def prjUnderscored = PRJ.replace('-', '_')

        // Check if any LIB_VERSIONS contains "gtk"
        boolean hasGTK = LIB_VERSIONS.any { it.contains('gtk') }

        // Gather all source files in the SRC_C directory, excluding main.c
        def sourceFiles = fileTree(dir: SRC_C, include: '**/*.c').files
        def sourceFilePaths = sourceFiles.collect { "${SRC_C}/${it.name}" }.join(' ')

        // Create the Makefile.am content
        def makefileContent = """\
bin_PROGRAMS = ${PRJ}
${prjUnderscored}_SOURCES = ${sourceFilePaths}
"""

        if (hasGTK) {
            makefileContent += """\
${prjUnderscored}_CFLAGS = \$(GTK_CFLAGS)
${prjUnderscored}_LDADD = \$(GTK_LIBS)
"""
        }

        def sourceFilePaths2 = sourceFiles.collect { "${it.name}" }.join(' ')
        // Prepare makefileContent2 for additional sources
        def makefileContent2 = """\
${prjUnderscored}_SOURCES += ${sourceFilePaths2}
"""

        // Write the content to the respective Makefile.am files
        makefileFile.text = makefileContent
        def makefileFile2 = file("${SRC_C}/Makefile.am")
        makefileFile2.text = makefileContent2
        
        // Print messages indicating successful generation
        println "Generated ${SRC_C}/Makefile.am"
        println "Generated ./Makefile.am"
    }
}


// Task to perform traditional make process
task make {
    dependsOn generateConfigureAc
    dependsOn generateMakefileAm
    doLast {
        // Create the BUILD_DEBUG directory if it doesn't exist
        def buildDebugDir = file(BUILD_DEBUG)
        if (!buildDebugDir.exists()) {
            buildDebugDir.mkdirs()
            println "Created directory: ${BUILD_DEBUG}"
        }
        println "running autoconf --install"

        // Run autoreconf --install
        runCommand("autoreconf --install")

        // Run ./configure
        runCommand("./configure")

        // Run make
        runCommand("make")

        // Move generated files to the BUILD_DEBUG folder
        def srcFile = file(PRJ)
        if (srcFile.exists()) {
            def destFile = file("${BUILD_DEBUG}/${PRJ}")
            srcFile.renameTo(destFile)
        }
        println "Done. Please execute: ${BUILD_DEBUG}/${PRJ}"
    }
}

// Clean task
tasks.named('clean') {
    doLast {
        // Additional clean logic if needed
        println "Cleaning up additional generated files..."

        // List of files and directories to clean
        def filesToDelete = [
            file("Makefile"),
            file("configure"),
            file("${projectDir}/autom4te.cache"),
            file("aclocal.m4"),
            file("config.log"),
            file("config.status"),
            file("Makefile.in"),
            file("install-sh"),
            file("compile"),
            file("configure~"),
            file("depcomp"),
            file("missing"),
            file("configure.ac"),
            file("Makefile.am"),
            file("${SRC_C}/.deps"),
            file("${SRC_C}/Makefile.am"),
            file("${SRC_C}/.dirstamp")
        ]

        // Delete the specified files and directories
        filesToDelete.each { fileToDelete ->
            if (fileToDelete.exists()) {
                if (fileToDelete.isDirectory()) {
                    fileToDelete.deleteDir()
                    println "Deleted directory: ${fileToDelete}"
                } else {
                    fileToDelete.delete()
                    println "Deleted file: ${fileToDelete}"
                }
            }
        }

        // Clean up object files in source directory
        fileTree(dir: SRC_C, include: '**/*.o').each { file ->
            if (file.exists()) {
                file.delete()
                println "Deleted file: ${file}"
            }
        }

        // Clean up build directory
        def buildDir = file(BUILD)
        if (buildDir.exists()) {
            buildDir.deleteDir()
            println "Deleted directory: ${buildDir}"
        }

        println "Cleanup completed."
    }
}

// Ensure dependencies are installed before building
tasks.named('assemble') {
    dependsOn installDependencies
    dependsOn generateConfigureAc // Ensure configure.ac is generated before assembling
    dependsOn generateMakefileAm // Ensure Makefile.am is generated before assembling
}

// Custom run task
tasks.register('run', Exec) {
    commandLine file("${BUILD_DEBUG}/${PRJ}").absolutePath
}
```

7. **Build the Application**:
   Run the following command to build the application using Gradle:
   ```bash
   gradle build
   ```

8. **Run the Application**:
   After building, you can run the application using:
   ```bash
   gradle run
   ```

9. **Clean Up**:
   To clean up the generated files, run:
   ```bash
   gradle clean
   ``` 

By following these steps, you will have successfully transitioned from using Apache Ant to Gradle for building your GNOME application.

## Conclusion
The design requirements for the GNOME POE application involve careful consideration of file organization, modularity through header files, and a robust Gradle build script. By adhering to modern C standards and utilizing external configurations, the project aims to achieve flexibility and maintainability.