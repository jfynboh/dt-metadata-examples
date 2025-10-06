# Makefile for Node.js Dynatrace Example

.PHONY: run install test clean help

# Default target
all: run

# Run the example directly
run:
	@echo "Running Dynatrace Node.js Example..."
	@echo "====================================="
	@node example.js

# Install dependencies (none needed for this example)
install:
	@echo "No dependencies to install for this example"

# Run with npm
npm-run:
	@echo "Running with npm..."
	@npm start

# Run tests
test:
	@echo "Running tests..."
	@node test.js

# Run with npm test
npm-test:
	@echo "Running tests with npm..."
	@npm test

# Check Node.js version
version:
	@echo "Node.js version:"
	@node --version
	@echo "npm version:"
	@npm --version

# Clean up (nothing to clean for this example)
clean:
	@echo "Nothing to clean"

# Show help
help:
	@echo "Available targets:"
	@echo "  run        - Run the example directly with 'node'"
	@echo "  npm-run    - Run the example with 'npm start'"
	@echo "  test       - Run tests directly with 'node'"
	@echo "  npm-test   - Run tests with 'npm test'"
	@echo "  install    - Install dependencies (none needed)"
	@echo "  version    - Show Node.js and npm versions"
	@echo "  clean      - Clean up (nothing to clean)"
	@echo "  help       - Show this help message"