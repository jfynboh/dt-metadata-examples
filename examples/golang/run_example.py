#!/usr/bin/env python3
"""
Python wrapper to run the Go example.
Useful for cross-platform execution and integration with larger Python workflows.
"""

import subprocess
import sys
import os
from pathlib import Path

def run_go_example():
    """Run the Go example and handle output"""
    
    # Get the directory where this script is located
    script_dir = Path(__file__).parent
    golang_dir = script_dir
    
    # Change to the golang directory
    original_cwd = os.getcwd()
    os.chdir(golang_dir)
    
    try:
        print("Running Dynatrace OneAgent SDK Go Example...")
        print("=" * 50)
        
        # Check if go is available
        try:
            subprocess.run(["go", "version"], check=True, capture_output=True)
        except (subprocess.CalledProcessError, FileNotFoundError):
            print("Error: Go is not installed or not in PATH")
            return 1
        
        # Run the Go example
        result = subprocess.run(["go", "run", "example.go"], 
                              capture_output=True, text=True)
        
        # Print output
        if result.stdout:
            print("Output:")
            print(result.stdout)
        
        if result.stderr:
            print("Errors:")
            print(result.stderr)
        
        print("=" * 50)
        
        if result.returncode == 0:
            print("Example completed successfully!")
        else:
            print(f"Example failed with exit code {result.returncode}")
        
        return result.returncode
        
    except Exception as e:
        print(f"Error running Go example: {e}")
        return 1
    
    finally:
        # Restore original working directory
        os.chdir(original_cwd)

if __name__ == "__main__":
    sys.exit(run_go_example())