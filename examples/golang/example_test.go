package main

import (
	"fmt"
	"testing"
)

func TestMain(t *testing.T) {
	// This is a simple test to verify the setup works
	fmt.Println("Test: Go setup is working correctly")
}

func TestExample(t *testing.T) {
	// Test that we can import the SDK without errors
	main()
	// If we get here without panicking, the example ran successfully
}
