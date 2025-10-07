package com.dynatrace.metadata;

import java.io.*;
import java.nio.file.*;
import java.util.*;
import com.fasterxml.jackson.databind.ObjectMapper;
import com.fasterxml.jackson.core.type.TypeReference;
import com.dynatrace.oneagent.sdk.OneAgentSDKFactory;
import com.dynatrace.oneagent.sdk.api.OneAgentSDK;
import com.dynatrace.oneagent.sdk.api.infos.TraceContextInfo;

public class Example {
    
    // getMetadataFromFiles reads and parses metadata from multiple files, the result will not change between executions
    public static Map<String, String> getMetadataFromFiles() {
        Map<String, String> dtMetadata = new HashMap<>();
        
        String[] files = {
            "dt_metadata_e617c525669e072eebe3d0f08212e8f2.json",
            "/var/lib/dynatrace/enrichment/dt_metadata.json",
            "/var/lib/dynatrace/enrichment/dt_host_metadata.json"
        };
        
        ObjectMapper objectMapper = new ObjectMapper();
        
        for (String name : files) {
            try {
                //System.out.println("File: " + name);
                
                String filePath;
                if (name.startsWith("/var")) {
                    filePath = name;
                } else {
                    // Read the file path from the file (similar to JS/Go logic)
                    try {
                        filePath = Files.readString(Paths.get(name)).trim();
                    } catch (IOException e) {
                        continue;
                    }
                }
                
                // Check if file exists before parsing
                Path path = Paths.get(filePath);
                if (Files.exists(path)) {
                    try {
                        String jsonContent = Files.readString(path);
                        Map<String, String> parsedData = objectMapper.readValue(
                            jsonContent, 
                            new TypeReference<Map<String, String>>() {}
                        );
                        
                        // Merge parsedData into dtMetadata
                        dtMetadata.putAll(parsedData);
                    } catch (IOException e) {
                        System.out.println("Error parsing file " + filePath + ": " + e.getMessage());
                    }
                } else {
                    //System.out.println("File does not exist: " + filePath);
                }
            } catch (Exception e) {
                System.out.println("Exception: " + e.getMessage());
            }
        }
        
        return dtMetadata;
    }
    
    // getSpanAndTraceIDs retrieves current span and trace IDs from OneAgent SDK
    public static Map<String, String> getSpanAndTraceIDs() {
        Map<String, String> ids = new HashMap<>();
        
        try {
            OneAgentSDK oneAgentSdk = OneAgentSDKFactory.createInstance();
            TraceContextInfo traceContext = oneAgentSdk.getTraceContextInfo();
            
            if (traceContext.isValid()) {
                String traceId = traceContext.getTraceId();
                String spanId = traceContext.getSpanId();
            
                ids.put("spanId", spanId);
                ids.put("traceId", traceId);
            }
        } catch (Exception e) {
            //System.out.println("Error getting span/trace IDs: " + e.getMessage());

        }
        
        return ids;
    }
    
    // formatMetadataAsString formats metadata in the requested format: [!dt key1=value1, key2=value2, key3=value3,key4=value4]
    public static String formatMetadataAsString(Map<String, String> metadata, Map<String, String> traceData) {
        if (metadata.isEmpty()) {
            return ""; // Empty string when no metadata
        }
        
        List<String> pairs = new ArrayList<>();
        for (Map.Entry<String, String> entry : metadata.entrySet()) {
            pairs.add(entry.getKey() + "=" + entry.getValue());
        }
        
        for (Map.Entry<String, String> entry : traceData.entrySet()) {
            pairs.add(entry.getKey() + "=" + entry.getValue());
        }

        return "[!dt " + String.join(", ", pairs) + "]";
    }
    
    public static void main(String[] args) {
        try {
            // Get span and trace IDs
            Map<String, String> traceIds = getSpanAndTraceIDs();
            System.out.println("Span ID: " + traceIds.get("spanId"));
            System.out.println("Trace ID: " + traceIds.get("traceId"));
            
            Map<String, String> dtMetadata = null;

            // Only read files if metadata is empty
            if (dtMetadata == null) {
                dtMetadata = getMetadataFromFiles();
            }
            System.out.println("Meta data: " + dtMetadata);
            System.out.println(formatMetadataAsString(dtMetadata, traceIds));
            
            // Sleep for 5 minutes (300,000 milliseconds)
            System.out.println("Sleeping for 5 minutes...");
            Thread.sleep(300000);
            System.out.println("Sleep completed.");
            
        } catch (InterruptedException e) {
            System.out.println("Sleep interrupted: " + e.getMessage());
        }
    }
}