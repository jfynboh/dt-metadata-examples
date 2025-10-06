# Node.js Examples

This directory contains Node.js examples for Dynatrace enrichment metadata extraction.

## Files

- `example.js` - Main example demonstrating Dynatrace enrichment metadata extraction
- `package.json` - Node.js package configuration
- `run.sh` - Shell script wrapper to run the example
- `Makefile` - Make targets for running and testing
- `run_example.py` - Python wrapper for cross-platform execution
- `test.js` - Basic test file

## Quick Start

### Option 1: Direct Node.js run
```bash
node example.js
```

### Option 2: Using npm scripts
```bash
npm start
# or
npm run dev
```

### Option 3: Using the shell wrapper
```bash
./run.sh
```

### Option 4: Using Make
```bash
make run
```

### Option 5: Using Python wrapper
```bash
python3 run_example.py
```

## Dependencies

- Node.js 14.0.0+
- No external dependencies required

## How it Works

The example attempts to read Dynatrace enrichment metadata from various standard locations:
- Local metadata file
- `/var/lib/dynatrace/enrichment/dt_metadata.json`
- `/var/lib/dynatrace/enrichment/dt_host_metadata.json`

When no Dynatrace agent is running, the example will show empty metadata, which is expected behavior.