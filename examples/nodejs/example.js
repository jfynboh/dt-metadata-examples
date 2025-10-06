
const fs = require("fs");

// Import OneAgent SDK for span and trace ID retrieval
let oneAgent;
try {
    oneAgent = require("@dynatrace/oneagent-sdk");
} catch (error) {
    console.log("OneAgent SDK not available:", error.message);
    oneAgent = null;
}

// Function to get span and trace IDs
function getSpanAndTraceIDs() {
    if (!oneAgent) {
        return { spanId: "", traceId: "" };
    }
    
    try {
        const traceContext = oneAgent.getTraceContext();
        if (!traceContext) {
            return { spanId: "", traceId: "" };
        }
        
        const spanId = traceContext.getSpanId ? traceContext.getSpanId() : "";
        const traceId = traceContext.getTraceId ? traceContext.getTraceId() : "";
        return { spanId, traceId };
    } catch (error) {
        console.log("Error getting span/trace IDs:", error.message);
        return { spanId: "", traceId: "" };
    }
}

let dtmetadata = {};

// The result will not change between executions of reading these files
for (let name of ['dt_metadata_e617c525669e072eebe3d0f08212e8f2.json', '/var/lib/dynatrace/enrichment/dt_metadata.json', '/var/lib/dynatrace/enrichment/dt_host_metadata.json']) {
  try {
    //console.log("File: " + name)
    const filePath = name.startsWith("/var") ? name : fs.readFileSync(name).toString('utf-8').trim();
    if (fs.existsSync(filePath)) {
      const parsedData = JSON.parse(fs.readFileSync(filePath).toString('utf-8'));
      dtmetadata = Object.assign(dtmetadata, parsedData);
    }
    //break
  } catch (e) { 
    console.log("Exception:", e);
  }
}

// Get and display span and trace IDs
const { spanId, traceId } = getSpanAndTraceIDs();
console.log(`Span ID: ${spanId}`);
console.log(`Trace ID: ${traceId}`);

console.log("Meta data: " + JSON.stringify(dtmetadata, null, 2));

// Format and print in the requested format for unstructured logs: [!dt key1=value1, key2=value2, key3=value3,key4=value4]
function formatMetadataAsString(metadata) {
    if (Object.keys(metadata).length === 0) {
        return ""; // Empty string when no metadata
    }
    
    const pairs = Object.entries(metadata).map(([key, value]) => `${key}=${value}`);
    return `[!dt ${pairs.join(', ')}]`;
}

console.log(formatMetadataAsString(dtmetadata));

// Sleep for 5 minutes (300,000 milliseconds)
console.log("Sleeping for 5 minutes...");
setTimeout(() => {
    console.log("Sleep completed.");
    process.exit(0);
}, 300000);
