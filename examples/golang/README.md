# Go Examples

This directory contains Go examples for Dynatrace OneAgent SDK integration.

## Files

- `example.go` - Main example demonstrating Dynatrace enrichment metadata extraction
- `go.mod` - Go module definition
- `run.sh` - Shell script wrapper to run the example
- `Makefile` - Make targets for building and running

## Quick Start

### Option 1: Direct Go run
```bash
go run example.go
```

### Option 2: Using the shell wrapper
```bash
./run.sh
```

### Option 3: Using Make
```bash
make run
```

## Building

To build a binary:
```bash
go build -o example example.go
```

Or using Make:
```bash
make build
```

## Dependencies

- Go 1.19+
- Dynatrace OneAgent SDK for Go