#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <vector>
#include <filesystem>
#include <thread>
#include <chrono>
#include <sstream>
#include <stdexcept>
#include <cstdlib>
#include "json.hpp"

// Conditional OneAgent SDK inclusion
#ifndef ONEAGENT_SDK_NOT_AVAILABLE
    #include <onesdk/onesdk.h>
    #define ONESDK_AVAILABLE 1
#else
    #define ONESDK_AVAILABLE 0
#endif

using json = nlohmann::json;
using namespace std;

/**
 * Get span and trace IDs using Dynatrace OneAgent SDK for C
 */
map<string, string> getSpanAndTraceIDs() {
    map<string, string> ids;
    
#if ONESDK_AVAILABLE
    // Use OneAgent SDK for C to get W3C trace context
    char trace_id[ONESDK_TRACE_ID_BUFFER_SIZE];
    char span_id[ONESDK_SPAN_ID_BUFFER_SIZE];
    
    // Get current trace context
    onesdk_result_t context_result = onesdk_tracecontext_get_current(trace_id, sizeof(trace_id), span_id, sizeof(span_id));
    
    if (context_result == ONESDK_SUCCESS) {
        ids["spanId"] = string(span_id);
        ids["traceId"] = string(trace_id);
        ids["source"] = "oneagent_sdk";
    } else {
        
            ids["spanId"] = "";
            ids["traceId"] = "";
            ids["source"] = "";
    }
#else
    // OneAgent SDK not available,
        ids["spanId"] = "";
        ids["traceId"] = "";
        ids["source"] = "sdk_not_compiled";

#endif
    
    return ids;
}

/**
 * Read and parse metadata from multiple files, the result will not change between executions
 */
map<string, string> getMetadataFromFiles() {
    map<string, string> dtMetadata;
    
    vector<string> files = {
        "dt_metadata_e617c525669e072eebe3d0f08212e8f2.json",
        "/var/lib/dynatrace/enrichment/dt_metadata.json",
        "/var/lib/dynatrace/enrichment/dt_host_metadata.json"
    };
    
    for (const auto& name : files) {
        try {
            //cout << "File: " << name << endl;
            
            string filePath;
            if (name.substr(0, 4) == "/var") {
                filePath = name;
            } else {
                // Read the file path from the file (similar to other implementations)
                ifstream pathFile(name);
                if (!pathFile.is_open()) {
                    continue;
                }
                
                string line;
                if (getline(pathFile, line)) {
                    // Trim whitespace
                    line.erase(0, line.find_first_not_of(" \t\n\r\f\v"));
                    line.erase(line.find_last_not_of(" \t\n\r\f\v") + 1);
                    filePath = line;
                } else {
                    continue;
                }
                pathFile.close();
            }
            
            // Check if file exists before parsing
            if (filesystem::exists(filePath)) {
                try {
                    ifstream jsonFile(filePath);
                    if (!jsonFile.is_open()) {
                        cout << "Error opening file: " << filePath << endl;
                        continue;
                    }
                    
                    json parsedData;
                    jsonFile >> parsedData;
                    jsonFile.close();
                    
                    // Merge parsedData into dtMetadata
                    if (parsedData.is_object()) {
                        for (auto& [key, value] : parsedData.items()) {
                            if (value.is_string()) {
                                dtMetadata[key] = value.get<string>();
                            } else {
                                dtMetadata[key] = value.dump();
                            }
                        }
                    }
                } catch (const json::exception& e) {
                    cout << "Error parsing file " << filePath << ": " << e.what() << endl;
                } catch (const exception& e) {
                    cout << "Error reading file " << filePath << ": " << e.what() << endl;
                }
            } else {
                //cout << "File does not exist: " << filePath << endl;
            }
        } catch (const exception& e) {
            cout << "Exception: " << e.what() << endl;
        }
    }
    
    return dtMetadata;
}

/**
 * Format metadata in the requested format: [!dt key1=value1, key2=value2, key3=value3,key4=value4]
 */
string formatMetadataAsString(const map<string, string>& metadata) {
    if (metadata.empty()) {
        return ""; // Empty string when no metadata
    }
    
    vector<string> pairs;
    for (const auto& [key, value] : metadata) {
        pairs.push_back(key + "=" + value);
    }
    
    stringstream ss;
    ss << "[!dt ";
    for (size_t i = 0; i < pairs.size(); ++i) {
        if (i > 0) ss << ", ";
        ss << pairs[i];
    }
    ss << "]";
    
    return ss.str();
}

/**
 * Main entry point
 */
int main() {
    try {
#if ONESDK_AVAILABLE
        // Initialize OneAgent SDK
        onesdk_result_t init_result = onesdk_initialize();
        onesdk_tracer_handle_t tracer = ONESDK_INVALID_HANDLE;
        
        if (init_result != ONESDK_SUCCESS) {
            cout << "Warning: OneAgent SDK initialization failed with code " << init_result << endl;
        } else {
            // Create a custom service tracer to establish trace context
            tracer = onesdk_customservicetracer_create(
                onesdk_asciistr("metadata-reader"),
                onesdk_asciistr("metadata-examples"));
            
            if (tracer != ONESDK_INVALID_HANDLE) {
                onesdk_tracer_start(tracer);
            }
        }
#else
        cout << "OneAgent SDK not available - using environment variables only" << endl;
#endif
        
        // Get span and trace IDs
        auto traceIds = getSpanAndTraceIDs();
        cout << "Span ID: " << traceIds["spanId"] << endl;
        cout << "Trace ID: " << traceIds["traceId"] << endl;
        if (traceIds.find("source") != traceIds.end()) {
            cout << "Source: " << traceIds["source"] << endl;
        }
        
        map<string, string> dtMetadata;

        // Only read files if metadata is empty
        if (dtMetadata.empty()) {
            dtMetadata = getMetadataFromFiles();
        }
        
        // Print metadata in dictionary format
        cout << "Meta data: {";
        bool first = true;
        for (const auto& [key, value] : dtMetadata) {
            if (!first) cout << ", ";
            cout << key << ": " << value;
            first = false;
        }
        cout << "}" << endl;
        
        cout << formatMetadataAsString(dtMetadata) << endl;
        
        // Sleep for 5 minutes (300 seconds)
        cout << "Sleeping for 5 minutes..." << endl;
        this_thread::sleep_for(chrono::seconds(300));
        cout << "Sleep completed." << endl;
        
#if ONESDK_AVAILABLE
        // End tracer and cleanup
        if (tracer != ONESDK_INVALID_HANDLE) {
            onesdk_tracer_end(tracer);
        }
        
        // Shutdown OneAgent SDK
        if (init_result == ONESDK_SUCCESS) {
            onesdk_shutdown();
        }
#endif
        
    } catch (const exception& e) {
        cout << "Error in main: " << e.what() << endl;
        return 1;
    }
    
    return 0;
}