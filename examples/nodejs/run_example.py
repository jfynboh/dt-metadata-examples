#!/usr/bin/env python3
"""
Python wrapper to run the Node.js example.
Useful for cross-platform execution and integration with larger Python workflows.
"""

import subprocess
import sys
import os
from pathlib import Path

def run_nodejs_example():
    """Run the Node.js example and handle output"""
    
    # Get the directory where this script is located
    script_dir = Path(__file__).parent
    nodejs_dir = script_dir
    
    # Change to the nodejs directory
    original_cwd = os.getcwd()
    os.chdir(nodejs_dir)
    
    try:
        print("Running Dynatrace Node.js Example...")
        print("=" * 50)
        
        # Check if node is available
        try:
            result = subprocess.run(["node", "--version"], check=True, capture_output=True, text=True)
            print(f"Node.js version: {result.stdout.strip()}")
            print()
        except (subprocess.CalledProcessError, FileNotFoundError):
            print("Error: Node.js is not installed or not in PATH")
            return 1
        
        # Run the Node.js example
        result = subprocess.run(["node", "example.js"], 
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
        print(f"Error running Node.js example: {e}")
        return 1
    
    finally:
        # Restore original working directory
        os.chdir(original_cwd)

if __name__ == "__main__":
    sys.exit(run_nodejs_example())