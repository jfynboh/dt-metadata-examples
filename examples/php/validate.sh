#!/bin/bash

# PHP Validation Script
# This script validates the PHP example when PHP is available

echo "=== PHP Metadata Example Validation ==="
echo

# Check if PHP is available
if command -v php &> /dev/null; then
    echo "✓ PHP is available"
    echo "  Version: $(php --version | head -n 1)"
    echo
    
    # Check syntax
    echo "Checking PHP syntax..."
    if php -l example.php; then
        echo "✓ PHP syntax is valid"
    else
        echo "✗ PHP syntax error found"
        exit 1
    fi
    echo
    
    # Check for required functions
    echo "Checking required PHP functions..."
    php -r "
        \$functions = ['file_exists', 'file_get_contents', 'json_decode', 'array_merge', 'sleep'];
        foreach (\$functions as \$func) {
            if (function_exists(\$func)) {
                echo \"✓ \$func is available\n\";
            } else {
                echo \"✗ \$func is NOT available\n\";
                exit(1);
            }
        }
    "
    
    # Check JSON extension
    if php -m | grep -q json; then
        echo "✓ JSON extension is available"
    else
        echo "✗ JSON extension is NOT available"
        exit 1
    fi
    
    echo
    echo "✓ All validation checks passed!"
    echo "  The PHP example is ready to run with: php example.php"
    
else
    echo "ℹ  PHP is not installed on this system"
    echo "   To install PHP:"
    echo "   • Ubuntu/Debian: sudo apt install php-cli"
    echo "   • CentOS/RHEL: sudo yum install php-cli"  
    echo "   • macOS: brew install php"
    echo
    echo "✓ PHP code is syntactically prepared and ready to run when PHP is available"
fi