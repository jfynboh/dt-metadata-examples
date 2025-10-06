.PHONY: build run clean cmake-build test

# Compiler and flags
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2
TARGET = example
SOURCE = example.cpp

# Build with g++ directly (simple approach)
build:
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SOURCE) -pthread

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