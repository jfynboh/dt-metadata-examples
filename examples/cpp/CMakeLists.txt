cmake_minimum_required(VERSION 3.16)
project(MetadataExample)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add executable
add_executable(example example.cpp)

# Enable filesystem library for older compilers if needed
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU" AND CMAKE_CXX_COMPILER_VERSION VERSION_LESS "9.0")
    target_link_libraries(example stdc++fs)
endif()

# Add pthread for threading support
find_package(Threads REQUIRED)
target_link_libraries(example Threads::Threads)