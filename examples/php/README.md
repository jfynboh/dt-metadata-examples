# PHP Metadata Example

This is a PHP example that demonstrates reading Dynatrace metadata from various files.

## Prerequisites

- PHP 7.4 or higher (PHP 8.0+ recommended)
- JSON extension (usually included by default)

## Running

```bash
php example.php
```

Or with Make:

```bash
make run
```

Make the script executable and run directly:

```bash
chmod +x example.php
./example.php
```

## Project Structure

```
examples/php/
├── example.php         # Main PHP script
├── README.md          # This file
├── Makefile           # Build shortcuts
├── composer.json      # Composer configuration (optional)
└── run.sh             # Shell script for running
```

## Functionality

The application:
1. Reads metadata from three potential sources:
   - `dt_metadata_e617c525669e072eebe3d0f08212e8f2.json`
   - `/var/lib/dynatrace/enrichment/dt_metadata.json`
   - `/var/lib/dynatrace/enrichment/dt_host_metadata.json`

2. Parses JSON content and merges all metadata

3. Outputs metadata in two formats:
   - Raw array format: `{key1: value1, key2: value2, ...}`
   - Formatted string: `[!dt key1=value1, key2=value2, ...]`

4. Sleeps for 5 minutes to allow OneAgent attachment

## Features

- **Cross-platform**: Works on Linux, macOS, and Windows
- **No external dependencies**: Uses only PHP built-in functions
- **Modern PHP**: Uses type declarations and modern syntax
- **Robust error handling**: Comprehensive exception handling for file operations
- **JSON support**: Uses built-in JSON functions
- **PSR-12 compliant**: Follows PHP coding standards

## Dependencies

- **PHP Core**: Built-in functions only
  - `file_exists()` - File existence checking
  - `file_get_contents()` - File reading
  - `json_decode()` - JSON parsing
  - `array_merge()` - Array merging
  - `sleep()` - Sleep functionality

## PHP Version Compatibility

- **PHP 7.4+**: Fully supported
- **PHP 8.0+**: Recommended (native `str_starts_with()` available)
- **PHP 8.1+**: Latest features available

## Error Handling

- **File operations**: Checks file existence and readability
- **JSON parsing**: Validates JSON and reports parsing errors
- **Exception handling**: Catches and reports all exceptions
- **Graceful degradation**: Continues processing if individual files fail

## Usage Examples

```bash
# Run directly
php example.php

# Run with Make
make run

# Run as executable
chmod +x example.php
./example.php

# Check PHP version
php --version

# Validate syntax
php -l example.php
```

## Functions

### `getMetadataFromFiles(): array`
Reads and parses metadata from multiple JSON files, handling file path resolution and merging all metadata into a single associative array.

### `formatMetadataAsString(array $metadata): string`
Formats the metadata array into the standard `[!dt key=value, ...]` string format used across all language implementations.

### `main(): void`
Main execution function that orchestrates the metadata reading, formatting, output, and sleep functionality.