# Makefile for Go Dynatrace OneAgent SDK Example

.PHONY: run build clean test help

# Default target
all: run

# Run the example directly
run:
	@echo "Running Dynatrace OneAgent SDK Go Example..."
	@echo "=========================================="
	@go run example.go

# Build a binary
build:
	@echo "Building Go example..."
	@go build -o example example.go
	@echo "Binary created: example"

# Run the built binary
run-binary: build
	@echo "Running built binary..."
	@./example

# Clean up built files
clean:
	@echo "Cleaning up..."
	@rm -f example
	@go clean

# Run tests (if any exist)
test:
	@echo "Running tests..."
	@go test ./...

# Get dependencies
deps:
	@echo "Getting dependencies..."
	@go mod tidy
	@go mod download

# Show help
help:
	@echo "Available targets:"
	@echo "  run        - Run the example directly with 'go run'"
	@echo "  build      - Build the example binary"
	@echo "  run-binary - Build and run the binary"
	@echo "  clean      - Clean up built files"
	@echo "  test       - Run tests"
	@echo "  deps       - Get and tidy dependencies"
	@echo "  help       - Show this help message"