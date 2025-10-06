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
#include "json.hpp"

using json = nlohmann::json;
using namespace std;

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
        auto dtMetadata = getMetadataFromFiles();
        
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
        
    } catch (const exception& e) {
        cout << "Error in main: " << e.what() << endl;
        return 1;
    }
    
    return 0;
}