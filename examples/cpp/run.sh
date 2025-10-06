#!/bin/bash

# Check if C++ compiler is available
if ! command -v g++ &> /dev/null; then
    echo "Error: g++ compiler is not installed"
    echo "Please install g++:"
    echo "  Ubuntu/Debian: sudo apt install g++"
    echo "  CentOS/RHEL: sudo yum install gcc-c++"
    exit 1
fi

echo "Building and running C++ Metadata Example..."
make build && ./example