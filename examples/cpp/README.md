# C++ Metadata Example

This is a C++ example that demonstrates reading Dynatrace metadata from various files and retrieving trace context using the Dynatrace OneAgent SDK for C.

## Prerequisites

- C++17 compatible compiler (GCC 8+, Clang 7+, MSVC 2019+)
- CMake 3.16 or higher (optional, for CMake build)
- curl (for downloading dependencies)
- Dynatrace OneAgent SDK for C (see installation section below)

## OneAgent SDK Installation

The OneAgent SDK for C is required for trace context retrieval. Download from:
https://github.com/Dynatrace/OneAgent-SDK-for-C/releases

### Install SDK:
```bash
# Easy installation using Makefile
make install-oneagentsdk

# Or manual installation:
curl -L -o OneAgent-SDK-for-C-1.7.1.tar.gz \
  https://github.com/Dynatrace/OneAgent-SDK-for-C/archive/refs/tags/v1.7.1.tar.gz
tar -xzf OneAgent-SDK-for-C-1.7.1.tar.gz
mv OneAgent-SDK-for-C-1.7.1 oneagentsdk
rm OneAgent-SDK-for-C-1.7.1.tar.gz

# Optional: Copy to system location
sudo cp -r oneagentsdk/include/onesdk /usr/local/include/
sudo cp oneagentsdk/lib/linux-x86_64/libonesdk_static.a /usr/local/lib/
```

The build system will automatically detect the SDK in the local `oneagentsdk/` directory or system locations.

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
- **OneAgent SDK for C**: Dynatrace OneAgent SDK for trace context retrieval
- **libdl**: Dynamic library loader (Linux/Unix)

## Functionality

The application:
1. **Initializes OneAgent SDK**: Establishes connection with Dynatrace OneAgent
2. **Creates trace context**: Uses custom service tracer to establish active trace
3. **Retrieves trace IDs**: Gets current W3C trace context (trace ID and span ID) using OneAgent SDK
4. **Reads metadata** from three potential sources:
   - `dt_metadata_e617c525669e072eebe3d0f08212e8f2.json`
   - `/var/lib/dynatrace/enrichment/dt_metadata.json`
   - `/var/lib/dynatrace/enrichment/dt_host_metadata.json`
5. **Parses JSON content** and merges all metadata
6. **Outputs data** in multiple formats:
   - Trace IDs: `Span ID: <span_id>`, `Trace ID: <trace_id>`
   - Raw map format: `{key1: value1, key2: value2, ...}`
   - Formatted string: `[!dt key1=value1, key2=value2, ...]`
7. **Sleeps for 5 minutes** to allow monitoring and trace completion
8. **Cleans up resources**: Ends tracer and shuts down OneAgent SDK

## Features

- **Modern C++**: Uses C++17 features (structured bindings, filesystem, etc.)
- **Cross-platform**: Works on Linux, macOS, and Windows
- **Header-only JSON**: Uses nlohmann/json for reliable JSON parsing
- **Robust error handling**: Comprehensive exception handling for file operations
- **Multiple build systems**: Supports both Make and CMake

## Build Commands

```bash
# Install OneAgent SDK (first time only)
make install-oneagentsdk

# Install other dependencies (download json.hpp)
make install

# Simple build
make build

# CMake build (requires cmake)
make cmake-build

# Run application
make run

# Clean build artifacts
make clean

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

- **OneAgent SDK for C**: Dynatrace OneAgent SDK
  - Download from GitHub releases
  - Static library linking
  - Apache 2.0 licensed
  - Required for trace context retrieval

## OneAgent SDK Features

The application uses the OneAgent SDK for:
- **W3C Trace Context**: Retrieves current trace ID and span ID
- **Service Tracing**: Creates custom service tracer for metadata operations  
- **Automatic Fallback**: Falls back to environment variables if SDK fails
- **Cross-platform**: Works on Linux, Windows, and Solaris SPARC

## Trace Context Retrieval

The SDK provides trace context through `onesdk_tracecontext_get_current()`:
- **Success**: Returns W3C compliant trace and span IDs
- **Fallback**: Uses `DT_TRACE_ID` and `DT_SPAN_ID` environment variables
- **No trace**: Returns "not-available" when no active trace exists