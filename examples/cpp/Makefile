.PHONY: build run clean cmake-build test

# Compiler and flags
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2
TARGET = example
SOURCE = example.cpp

# OneAgent SDK paths (search common locations)
ONESDK_INCLUDE_DIRS = -I./oneagentsdk/include -I/usr/local/include -I/opt/dynatrace/oneagent/sdk/include
ONESDK_LIB_DIRS = -L./oneagentsdk/lib/linux-x86_64 -L/usr/local/lib -L/opt/dynatrace/oneagent/sdk/lib
ONESDK_LIBS = -lonesdk_static -ldl

# Build with g++ directly (simple approach)
build:
	@echo "Building with OneAgent SDK support..."
	$(CXX) $(CXXFLAGS) $(ONESDK_INCLUDE_DIRS) -o $(TARGET) $(SOURCE) $(ONESDK_LIB_DIRS) $(ONESDK_LIBS) -pthread || \
	(echo "Warning: OneAgent SDK not found, building without SDK..."; \
	 $(CXX) $(CXXFLAGS) -DONEAGENT_SDK_NOT_AVAILABLE -o $(TARGET) $(SOURCE) -pthread)

# Build with CMake (alternative approach)
cmake-build:
	mkdir -p build
	cd build && cmake .. && make

# Run the example
run: build
	./$(TARGET)

# Clean build artifacts
clean:
	rm -f $(TARGET)
	rm -rf build/

# Test compilation
test: build
	@echo "Build test passed"

# Install dependencies (download json header if missing)
install:
	@if [ ! -f json.hpp ]; then \
		echo "Downloading nlohmann/json header..."; \
		curl -o json.hpp https://raw.githubusercontent.com/nlohmann/json/develop/single_include/nlohmann/json.hpp; \
	else \
		echo "Dependencies already installed"; \
	fi
	@echo "Note: OneAgent SDK for C must be installed separately."
	@echo "Download from: https://github.com/Dynatrace/OneAgent-SDK-for-C/releases"

# Install OneAgent SDK (helper target)
install-oneagentsdk:
	@echo "Downloading OneAgent SDK for C source code..."
	@if [ ! -d oneagentsdk ]; then \
		if curl -L -o OneAgent-SDK-for-C-1.7.1.tar.gz https://github.com/Dynatrace/OneAgent-SDK-for-C/archive/refs/tags/v1.7.1.tar.gz; then \
			tar -xzf OneAgent-SDK-for-C-1.7.1.tar.gz && \
			mv OneAgent-SDK-for-C-1.7.1 oneagentsdk && \
			rm OneAgent-SDK-for-C-1.7.1.tar.gz && \
			echo "OneAgent SDK source installed in ./oneagentsdk/"; \
		else \
			echo "Failed to download OneAgent SDK. Please download manually from:"; \
			echo "https://github.com/Dynatrace/OneAgent-SDK-for-C/releases"; \
			exit 1; \
		fi; \
	else \
		echo "OneAgent SDK already present in ./oneagentsdk/"; \
	fi