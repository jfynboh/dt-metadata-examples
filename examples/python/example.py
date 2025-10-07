#!/usr/bin/env python3

import json
import os
import time
from pathlib import Path

# Try to import OneAgent SDK for span and trace ID retrieval
try:
    import oneagent
    oneagent_available = True
except ImportError:
    oneagent_available = False
    print("OneAgent SDK not available. Install with: pip install oneagent-sdk")

def get_span_and_trace_ids():
    """Get span and trace IDs from OneAgent SDK"""
    ids = {}
    
    if not oneagent_available:
        ids["spanId"] = ""
        ids["traceId"] = ""
        ids["source"] = ""
        return ids
    
    try:
        sdk = oneagent.get_sdk()
        trace_context = sdk.get_trace_context()
        
        if trace_context is None:
            ids["spanId"] = ""
            ids["traceId"] = ""
            ids["source"] = ""
        else:
            span_id = trace_context.span_id if hasattr(trace_context, 'span_id') else "not-available"
            trace_id = trace_context.trace_id if hasattr(trace_context, 'trace_id') else "not-available"
            
            ids["spanId"] = span_id
            ids["traceId"] = trace_id
            ids["source"] = "oneagent_sdk"
        
        return ids
    except Exception as e:
        print(f"Error getting span/trace IDs: {e}")
        ids["spanId"] = ""
        ids["traceId"] = ""
        ids["source"] = "error"
        return ids

# The result will not change between executions of reading these files
def get_metadata_from_files():
    """Read and parse metadata from multiple files"""
    dt_metadata = {}
    
    files = [
        "dt_metadata_e617c525669e072eebe3d0f08212e8f2.json",
        "/var/lib/dynatrace/enrichment/dt_metadata.json",
        "/var/lib/dynatrace/enrichment/dt_host_metadata.json"
    ]
    
    for name in files:
        try:
            #print(f"File: {name}")
            
            # Determine file path
            if name.startswith("/var"):
                file_path = name
            else:
                # Read the file path from the file (similar to JS/Go logic)
                try:
                    with open(name, 'r', encoding='utf-8') as f:
                        file_path = f.read().strip()
                except (IOError, FileNotFoundError):
                    continue
            
            # Check if file exists before parsing
            path = Path(file_path)
            if path.exists():
                try:
                    with open(file_path, 'r', encoding='utf-8') as f:
                        parsed_data = json.load(f)
                    
                    # Merge parsed_data into dt_metadata
                    dt_metadata.update(parsed_data)
                except (json.JSONDecodeError, IOError) as e:
                    print(f"Error parsing file {file_path}: {e}")

                
        except Exception as e:
            print(f"Exception: {e}")
    
    return dt_metadata

def format_metadata_as_string(metadata, trace):
    """Format metadata in the requested format: [!dt key1=value1, key2=value2, key3=value3,key4=value4]"""
    if not metadata:
        return ""  # Empty string when no metadata
    
    pairs = [f"{key}={value}" for key, value in metadata.items()]
    if 'traceId' in trace and trace['traceId'] is not None:
        pairs.append(f"traceId={trace['traceId']}")
    if 'spanId' in trace and trace['spanId'] is not None:
        pairs.append(f"spanId={trace['spanId']}")       

    return f"[!dt {', '.join(pairs)}]"

def main():
    """Main function"""
    try:
        # Get span and trace IDs
        trace_ids = get_span_and_trace_ids()
        print(f"Span ID: {trace_ids['spanId']}")
        print(f"Trace ID: {trace_ids['traceId']}")
        if 'source' in trace_ids:
            print(f"Source: {trace_ids['source']}")
        
        dt_metadata = None

        
        if dt_metadata is None:
            dt_metadata = get_metadata_from_files()
            
        print(f"Meta data: {dt_metadata}")
        print(format_metadata_as_string(dt_metadata, trace_ids))
        
        # Sleep for 5 minutes (300 seconds)
        print("Sleeping for 5 minutes...")
        time.sleep(300)
        print("Sleep completed.")
        
    except KeyboardInterrupt:
        print("\nSleep interrupted by user.")
    except Exception as e:
        print(f"Error in main: {e}")

if __name__ == "__main__":
    main()