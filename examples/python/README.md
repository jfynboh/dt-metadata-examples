# Python Metadata Example

This is a Python example that demonstrates reading Dynatrace metadata from various files.

## Prerequisites

- Python 3.6 or higher
- No external dependencies (uses only standard library)

## Running

```bash
python3 example.py
```

Or with Make:

```bash
make run
```

Make the script executable:

```bash
chmod +x example.py
./example.py
```

## Project Structure

```
examples/python/
├── example.py      # Main Python script
├── README.md       # This file
├── Makefile        # Build shortcuts
└── requirements.txt # Python dependencies (empty - uses stdlib only)
```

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

- **Pure Python**: Uses only standard library modules (json, os, time, pathlib)
- **Error handling**: Comprehensive exception handling for file operations
- **Cross-platform**: Works on Linux, macOS, and Windows
- **Executable**: Can be run directly with shebang line

## Dependencies

- Python 3.6+ standard library only:
  - `json` - JSON parsing
  - `os` - Operating system interface
  - `time` - Time-related functions  
  - `pathlib` - Object-oriented filesystem paths