package main

import (
	"encoding/json"
	"fmt"
	"maps"
	"os"
	"strings"
	"time"

	"github.com/Dynatrace/OneAgent-SDK-for-Go/sdk"
)

// getMetadataFromFiles reads and parses metadata from multiple files
// The result will not change between executions
func getMetadataFromFiles() map[string]string {
	dtMetadata := make(map[string]string)

	files := []string{
		"dt_metadata_e617c525669e072eebe3d0f08212e8f2.json",
		"/var/lib/dynatrace/enrichment/dt_metadata.json",
		"/var/lib/dynatrace/enrichment/dt_host_metadata.json",
	}

	for _, name := range files {
		//fmt.Println("File:", name)

		var filePath string
		if strings.HasPrefix(name, "/var") {
			filePath = name
		} else {
			if data, err := os.ReadFile(name); err == nil {
				filePath = strings.TrimSpace(string(data))
			} else {
				continue
			}
		}

		// Check if file exists before parsing
		if _, err := os.Stat(filePath); err == nil {
			if data, err := os.ReadFile(filePath); err == nil {
				var parsedData map[string]string
				if err := json.Unmarshal(data, &parsedData); err == nil {
					// Merge parsedData into dtMetadata
					maps.Copy(dtMetadata, parsedData)
				}
			}
		} else {
			//fmt.Println("File does not exist:", filePath)
		}
	}

	return dtMetadata
}

// getSpanAndTraceIDs retrieves current span and trace IDs from OneAgent SDK
func getSpanAndTraceIDs() map[string]string {
	traceIds := make(map[string]string)
	oneagentsdk := sdk.CreateInstance()
	if oneagentsdk == nil {
		return traceIds
	}

	// Get current trace context
	traceContext := oneagentsdk.GetTraceContextInfo()

	if traceContext.IsValid() {

		// Get trace and span IDs from context
		spanId := traceContext.GetSpanId()
		traceId := traceContext.GetTraceId()

		traceIds["spanId"] = spanId
		traceIds["traceId"] = traceId
	}

	return traceIds
}

// formatMetadata formats metadata in the requested format: [!dt key1=value1, key2=value2, key3=value3,key4=value4]
func formatMetadataAsString(metadata map[string]string, traceIds map[string]string) string {
	if len(metadata) == 0 {
		return "" // Empty string when no metadata
	}

	var pairs []string
	for key, value := range metadata {
		pairs = append(pairs, fmt.Sprintf("%s=%s", key, value))
	}

	for key, value := range traceIds {
		pairs = append(pairs, fmt.Sprintf("%s=%s", key, value))
	}

	return fmt.Sprintf("[!dt %s]", strings.Join(pairs, ", "))
}

func main() {
	// Get span and trace IDs
	traceIds := getSpanAndTraceIDs()
	fmt.Printf("Span ID: %s\n", traceIds["spanId"])
	fmt.Printf("Trace ID: %s\n", traceIds["traceId"])

	// Get metadata from files
	var dtMetadata map[string]string

	// Only read files if metadata is empty
	if dtMetadata == nil {
		dtMetadata = getMetadataFromFiles()
	}
	fmt.Printf("Meta data: %+v\n", dtMetadata)
	fmt.Println(formatMetadataAsString(dtMetadata, traceIds))

	time.Sleep(600 * time.Second) // Keep the application running to allow OneAgent to attach
}
