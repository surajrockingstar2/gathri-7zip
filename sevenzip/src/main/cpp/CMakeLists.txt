cmake_minimum_required(VERSION 3.10)
project(gathri_sevenzip C CXX)

# Android has both inside libc, so linking them by name must do nothing.
add_library(rt INTERFACE)
add_library(pthread INTERFACE)

# Upstream makes the JNI headers with javac during the build. Ours are ready in jni/, so that step does nothing.
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/jni)
set(JAVA_HEADER_COMPILE ${CMAKE_COMMAND} -E true)
set_property(GLOBAL PROPERTY SEVENZIPJBINDING_JAR ${CMAKE_CURRENT_SOURCE_DIR}/upstream/License.txt)

# Lets the linker leave out what is never called. Upstream sets this for GCC only.
add_compile_options(-ffunction-sections -fdata-sections)

add_subdirectory(upstream/jbinding-cpp)

# Our own addition to the same library; nothing upstream is changed for it.
target_sources(7-Zip-JBinding PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/options.cpp)
set_source_files_properties(options.cpp TARGET_DIRECTORY 7-Zip-JBinding PROPERTIES
    INCLUDE_DIRECTORIES ${CMAKE_CURRENT_SOURCE_DIR}/upstream/7zip/CPP)
