/**
 * Simple test file for the Node.js Dynatrace example
 */

console.log('Running Node.js Example Tests...');
console.log('================================');

// Test 1: Check if we can require fs module
try {
    const fs = require('fs');
    console.log('✓ Test 1 passed: fs module is available');
} catch (error) {
    console.error('✗ Test 1 failed: fs module not available:', error.message);
    process.exit(1);
}

// Test 2: Check if JSON parsing works
try {
    const testObj = { test: 'value' };
    const jsonString = JSON.stringify(testObj);
    const parsed = JSON.parse(jsonString);
    console.log('✓ Test 2 passed: JSON operations work correctly');
} catch (error) {
    console.error('✗ Test 2 failed: JSON operations failed:', error.message);
    process.exit(1);
}

// Test 3: Test the main example (by running it)
try {
    console.log('\n--- Running main example ---');
    require('./example.js');
    console.log('--- Main example completed ---\n');
    console.log('✓ Test 3 passed: Main example runs without throwing errors');
} catch (error) {
    console.error('✗ Test 3 failed: Main example threw an error:', error.message);
    process.exit(1);
}

console.log('\n================================');
console.log('All tests passed! 🎉');
process.exit(0);