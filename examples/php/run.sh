#!/bin/bash

# Check if PHP is installed
if ! command -v php &> /dev/null; then
    echo "Error: PHP is not installed"
    echo "Please install PHP:"
    echo "  Ubuntu/Debian: sudo apt install php-cli"
    echo "  CentOS/RHEL: sudo yum install php-cli"
    echo "  macOS: brew install php"
    exit 1
fi

# Check PHP version
PHP_VERSION=$(php -r "echo PHP_VERSION;")
echo "PHP Version: $PHP_VERSION"

# Check if JSON extension is available
if ! php -m | grep -q json; then
    echo "Error: JSON extension is not available"
    echo "Please install JSON extension:"
    echo "  Ubuntu/Debian: sudo apt install php-json"
    exit 1
fi

echo "Running PHP Metadata Example..."
php example.php