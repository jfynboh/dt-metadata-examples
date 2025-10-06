# .NET C# Metadata Example

This is a C# .NET example that demonstrates reading Dynatrace metadata from various files.

## Prerequisites

- .NET 8.0 SDK or higher
- NuGet (included with .NET SDK)

## Building

```bash
dotnet restore
dotnet build
```

## Running

```bash
dotnet run
```

Or with Make:

```bash
make build
make run
```

## Project Structure

```
examples/dotnet/
├── Program.cs                  # Main C# application
├── MetadataExample.csproj      # Project file
├── README.md                   # This file
└── Makefile                    # Build shortcuts
```

## Dependencies

- **.NET 8.0**: Target framework (current LTS version)
- **Newtonsoft.Json**: JSON serialization/deserialization library

## Functionality

The application:
1. Reads metadata from three potential sources:
   - `dt_metadata_e617c525669e072eebe3d0f08212e8f2.json`
   - `/var/lib/dynatrace/enrichment/dt_metadata.json`
   - `/var/lib/dynatrace/enrichment/dt_host_metadata.json`

2. Parses JSON content and merges all metadata

3. Outputs metadata in two formats:
   - Raw dictionary format
   - Formatted string: `[!dt key1=value1, key2=value2, ...]`

4. Sleeps for 5 minutes to allow OneAgent attachment

## Features

- **Cross-platform**: Runs on Windows, Linux, and macOS
- **Modern C#**: Uses .NET 6.0 with nullable reference types
- **Robust error handling**: Comprehensive exception handling for file operations
- **JSON support**: Uses Newtonsoft.Json for reliable JSON parsing
- **Clean architecture**: Well-structured with separate methods for different concerns

## Build Commands

```bash
# Restore dependencies
dotnet restore

# Build the application
dotnet build

# Run the application
dotnet run

# Publish for deployment
dotnet publish -c Release

# Clean build artifacts
dotnet clean
```