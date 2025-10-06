cmake_minimum_required(VERSION 3.16)
project(MetadataExample)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find OneAgent SDK for C
find_path(ONESDK_INCLUDE_DIR 
    NAMES onesdk/onesdk.h
    PATHS ${CMAKE_SOURCE_DIR}/oneagentsdk/include
          /opt/dynatrace/oneagent/sdk/include
          /usr/local/include
          /usr/include
    DOC "Path to OneAgent SDK for C headers"
)

find_library(ONESDK_LIBRARY
    NAMES onesdk_static onesdk
    PATHS ${CMAKE_SOURCE_DIR}/oneagentsdk/lib/linux-x86_64
          ${CMAKE_SOURCE_DIR}/oneagentsdk/lib
          /opt/dynatrace/oneagent/sdk/lib
          /usr/local/lib
          /usr/lib
    DOC "OneAgent SDK for C library"
)

# Add executable
add_executable(example example.cpp)

# Include OneAgent SDK headers if found
if(ONESDK_INCLUDE_DIR)
    target_include_directories(example PRIVATE ${ONESDK_INCLUDE_DIR})
    message(STATUS "Found OneAgent SDK headers: ${ONESDK_INCLUDE_DIR}")
else()
    message(WARNING "OneAgent SDK headers not found. Download from https://github.com/Dynatrace/OneAgent-SDK-for-C/releases")
endif()

# Link OneAgent SDK library if found
if(ONESDK_LIBRARY)
    target_link_libraries(example ${ONESDK_LIBRARY})
    message(STATUS "Found OneAgent SDK library: ${ONESDK_LIBRARY}")
else()
    message(WARNING "OneAgent SDK library not found. Download from https://github.com/Dynatrace/OneAgent-SDK-for-C/releases")
endif()

# Enable filesystem library for older compilers if needed
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU" AND CMAKE_CXX_COMPILER_VERSION VERSION_LESS "9.0")
    target_link_libraries(example stdc++fs)
endif()

# Add pthread for threading support
find_package(Threads REQUIRED)
target_link_libraries(example Threads::Threads)

# Add libdl for dynamic loading (required by OneAgent SDK on Linux)
if(UNIX AND NOT APPLE)
    target_link_libraries(example dl)
endif()