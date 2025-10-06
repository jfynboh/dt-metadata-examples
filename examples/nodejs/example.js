
const fs = require("fs");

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
