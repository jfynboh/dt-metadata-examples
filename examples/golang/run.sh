#!/bin/bash

# Simple wrapper script to run the Go example

echo "Running Dynatrace OneAgent SDK Go Example..."
echo "=========================================="

# Check if go is installed
if ! command -v go &> /dev/null; then
    echo "Error: Go is not installed or not in PATH"
    exit 1
fi

# Run the example
go run example.go

# Check exit status
if [ $? -eq 0 ]; then
    echo "=========================================="
    echo "Example completed successfully!"
else
    echo "=========================================="
    echo "Example failed with exit code $?"
    exit 1
fi