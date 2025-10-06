#!/bin/bash

# Simple wrapper script to run the Node.js example

echo "Running Dynatrace Node.js Example..."
echo "====================================="

# Check if node is installed
if ! command -v node &> /dev/null; then
    echo "Error: Node.js is not installed or not in PATH"
    exit 1
fi

# Show Node.js version
echo "Node.js version: $(node --version)"
echo

# Run the example
node example.js

# Check exit status
if [ $? -eq 0 ]; then
    echo "====================================="
    echo "Example completed successfully!"
else
    echo "====================================="
    echo "Example failed with exit code $?"
    exit 1
fi