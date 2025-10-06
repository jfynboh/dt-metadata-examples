#!/bin/bash

# Check if .NET is installed
if ! command -v dotnet &> /dev/null; then
    echo "Error: .NET SDK is not installed"
    echo "Please install .NET 6.0 or higher:"
    echo "  Ubuntu/Debian: sudo apt install dotnet-sdk-6.0"
    echo "  Or visit: https://dotnet.microsoft.com/download"
    exit 1
fi

echo "Building and running .NET Metadata Example..."
dotnet run