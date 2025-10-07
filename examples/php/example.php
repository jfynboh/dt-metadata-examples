#!/usr/bin/env php
<?php

/**
 * PHP Metadata Example
 * 
 * Reads and parses Dynatrace metadata from various files.
 * Similar functionality to Go, JavaScript, Java, Python, C#, and C++ versions.
 */

/**
 * Get span and trace IDs from Dynatrace OneAgent
 * 
 * @return array Associative array with spanId and traceId
 */
function getSpanAndTraceIDs(): array {
    // Try to get from environment variables (commonly set by OneAgent)
    $traceId = null;
    $spanId = null;
    try {
        if (!extension_loaded('oneagent')) {
            throw new Exception("OneAgent extension not loaded");
        }
        $oneagent = oneagent_get_instance();
        if ($oneagent === null) {
            throw new Exception("OneAgent instance is null");
        }
        $traceContextInfo = $oneagent->getTraceContextInfo();
        $traceId = $traceContextInfo->getTraceId();
        $spanId = $traceContextInfo->getSpanId();
    } catch (Exception $e) {
        // If Swallow Exception
    }
    
    return [
        'spanId' => $spanId,
        'traceId' => $traceId
    ];
}

/**
 * Read and parse metadata from multiple files, the result will not change between executions
 * 
 * @return array Associative array containing merged metadata
 */
function getMetadataFromFiles(): array {
    $dtMetadata = [];
    
    $files = [
        "dt_metadata_e617c525669e072eebe3d0f08212e8f2.json",
        "/var/lib/dynatrace/enrichment/dt_metadata.json",
        "/var/lib/dynatrace/enrichment/dt_host_metadata.json"
    ];
    
    foreach ($files as $name) {
        try {
            //echo "File: " . $name . PHP_EOL;
            
            $filePath = '';
            if (substr($name, 0, 4) === '/var') {
                $filePath = $name;
            } else {
                // Read the file path from the file (similar to other implementations)
                if (file_exists($name) && is_readable($name)) {
                    $content = file_get_contents($name);
                    if ($content !== false) {
                        $filePath = trim($content);
                    } else {
                        continue;
                    }
                } else {
                    continue;
                }
            }
            
            // Check if file exists before parsing
            if (file_exists($filePath) && is_readable($filePath)) {
                $jsonContent = file_get_contents($filePath);
                if ($jsonContent !== false) {
                    $parsedData = json_decode($jsonContent, true);
                    
                    if ($parsedData !== null && is_array($parsedData)) {
                        // Merge parsedData into dtMetadata
                        $dtMetadata = array_merge($dtMetadata, $parsedData);
                    } else {
                        echo "Error parsing JSON in file " . $filePath . ": " . json_last_error_msg() . PHP_EOL;
                    }
                } else {
                    echo "Error reading file: " . $filePath . PHP_EOL;
                }
            } else {
                //echo "File does not exist: " . $filePath . PHP_EOL;
            }
        } catch (Exception $e) {
            echo "Exception: " . $e->getMessage() . PHP_EOL;
        }
    }
    
    return $dtMetadata;
}

/**
 * Format metadata in the requested format: [!dt key1=value1, key2=value2, key3=value3,key4=value4]
 * 
 * @param array $metadata Associative array containing metadata
 * @return string Formatted string or empty string if no metadata
 */
function formatMetadataAsString(array $metadata, array $traceIds): string {
    if (empty($metadata)) {
        return ""; // Empty string when no metadata
    }
    
    $pairs = [];
    foreach ($metadata as $key => $value) {
        $pairs[] = $key . "=" . $value;
    }
    if (isset($traceIds["traceId"]) && $traceIds["traceId"] !== null) {
        $pairs[] = "traceId=" . $traceIds["traceId"];
    }
    if (isset($traceIds["spanId"]) && $traceIds["spanId"] !== null) {
        $pairs[] = "spanId=" . $traceIds["spanId"];
    }
    
    return "[!dt " . implode(", ", $pairs) . "]";
}

/**
 * Main execution function
 */
function main(): void {
    try {
        // Get span and trace IDs
        $traceIds = getSpanAndTraceIDs();
        echo "Span ID: " . $traceIds['spanId'] . PHP_EOL;
        echo "Trace ID: " . $traceIds['traceId'] . PHP_EOL;
        
        $dtMetadata = null;

        // Only read files if metadata is empty
        if ($dtMetadata === null) {
            $dtMetadata = getMetadataFromFiles();
        }
        
        // Print metadata in array format
        echo "Meta data: ";
        if (empty($dtMetadata)) {
            echo "{}";
        } else {
            $pairs = [];
            foreach ($dtMetadata as $key => $value) {
                $pairs[] = $key . ": " . $value;
            }
            echo "{" . implode(", ", $pairs) . "}";
        }
        echo PHP_EOL;
        
        echo formatMetadataAsString($dtMetadata, $traceIds) . PHP_EOL;
        
        // Sleep for 5 minutes (300 seconds)
        echo "Sleeping for 5 minutes..." . PHP_EOL;
        sleep(300);
        echo "Sleep completed." . PHP_EOL;
        
    } catch (Exception $e) {
        echo "Error in main: " . $e->getMessage() . PHP_EOL;
        exit(1);
    }
}

// Check if this script is being run directly (not included)
if (basename(__FILE__) === basename($_SERVER['SCRIPT_NAME'])) {
    main();
}

?>