# C++ Metadata Example

This is a C++ example that demonstrates reading Dynatrace metadata from various files.

## Prerequisites

- C++17 compatible compiler (GCC 8+, Clang 7+, MSVC 2019+)
- CMake 3.16 or higher (optional, for CMake build)
- curl (for downloading dependencies)

## Building

### Option 1: Using Make (simple)
```bash
make build
```

### Option 2: Using CMake
```bash
make cmake-build
# Or manually:
mkdir build && cd build
cmake ..
make
```

### Option 3: Manual compilation
```bash
g++ -std=c++17 -Wall -Wextra -O2 -o example example.cpp -pthread
```

## Running

```bash
make run
# Or directly:
./example
```

## Project Structure

```
examples/cpp/
├── example.cpp         # Main C++ application
├── json.hpp           # nlohmann/json header (downloaded)
├── CMakeLists.txt     # CMake build configuration
├── Makefile           # Make build configuration
└── README.md          # This file
```

## Dependencies

- **C++17 Standard Library**: filesystem, thread, iostream, etc.
- **nlohmann/json**: Header-only JSON library (automatically downloaded)
- **pthread**: POSIX threads (usually system provided)

## Functionality

The application:
1. Reads metadata from three potential sources:
   - `dt_metadata_e617c525669e072eebe3d0f08212e8f2.json`
   - `/var/lib/dynatrace/enrichment/dt_metadata.json`
   - `/var/lib/dynatrace/enrichment/dt_host_metadata.json`

2. Parses JSON content and merges all metadata

3. Outputs metadata in two formats:
   - Raw map format: `{key1: value1, key2: value2, ...}`
   - Formatted string: `[!dt key1=value1, key2=value2, ...]`

4. Sleeps for 5 minutes to allow OneAgent attachment

## Features

- **Modern C++**: Uses C++17 features (structured bindings, filesystem, etc.)
- **Cross-platform**: Works on Linux, macOS, and Windows
- **Header-only JSON**: Uses nlohmann/json for reliable JSON parsing
- **Robust error handling**: Comprehensive exception handling for file operations
- **Multiple build systems**: Supports both Make and CMake

## Build Commands

```bash
# Simple build
make build

# CMake build
make cmake-build

# Run application
make run

# Clean build artifacts
make clean

# Install dependencies (download json.hpp)
make install

# Test compilation
make test
```

## Compiler Requirements

- **GCC**: 8.0 or higher
- **Clang**: 7.0 or higher  
- **MSVC**: 2019 or higher
- **C++ Standard**: C++17

## External Dependencies

- **nlohmann/json**: Automatically downloaded as `json.hpp`
  - Single header file (~938KB)
  - No compilation required (header-only)
  - MIT licensed