.PHONY: run clean test install lint format check

# Run the PHP example
run:
	php example.php

# Test PHP syntax
test:
	php -l example.php
	@echo "Syntax check passed"

# Install dependencies (none needed for this example)
install:
	@echo "No dependencies to install - uses PHP built-in functions only"

# Clean any temporary files
clean:
	@echo "Nothing to clean"

# Lint PHP code (if phpcs is available)
lint:
	@command -v phpcs >/dev/null 2>&1 && phpcs --standard=PSR12 example.php || echo "phpcs not found, skipping linting"

# Format PHP code (if php-cs-fixer is available)
format:
	@command -v php-cs-fixer >/dev/null 2>&1 && php-cs-fixer fix example.php || echo "php-cs-fixer not found, skipping formatting"

# Check PHP version and extensions
check:
	@echo "PHP Version:"
	@php --version
	@echo ""
	@echo "JSON Extension:"
	@php -m | grep -i json || echo "JSON extension not found"
	@echo ""
	@echo "File Functions Available:"
	@php -r "echo function_exists('file_exists') ? 'file_exists: ✓' : 'file_exists: ✗'; echo PHP_EOL;"
	@php -r "echo function_exists('file_get_contents') ? 'file_get_contents: ✓' : 'file_get_contents: ✗'; echo PHP_EOL;"
	@php -r "echo function_exists('json_decode') ? 'json_decode: ✓' : 'json_decode: ✗'; echo PHP_EOL;"