using System;
using System.Collections.Generic;
using System.IO;
using System.Linq;
using System.Threading;
using Newtonsoft.Json;
using Dynatrace.OneAgent.Sdk;
using Dynatrace.OneAgent.Sdk.Api;

namespace Dynatrace.Metadata
{
    public class Program
    {
        /// <summary>
        /// Read and parse metadata from multiple files, the result will not change between executions
        /// </summary>
        /// <returns>Dictionary containing merged metadata</returns>
        public static Dictionary<string, string> GetMetadataFromFiles()
        {
            var dtMetadata = new Dictionary<string, string>();
            
            var files = new[]
            {
                "dt_metadata_e617c525669e072eebe3d0f08212e8f2.json",
                "/var/lib/dynatrace/enrichment/dt_metadata.json",
                "/var/lib/dynatrace/enrichment/dt_host_metadata.json"
            };
            
            foreach (var name in files)
            {
                try
                {
                    //Console.WriteLine($"File: {name}");
                    
                    string filePath;
                    if (name.StartsWith("/var"))
                    {
                        filePath = name;
                    }
                    else
                    {
                        // Read the file path from the file (similar to JS/Go/Python logic)
                        try
                        {
                            filePath = File.ReadAllText(name).Trim();
                        }
                        catch (FileNotFoundException)
                        {
                            continue;
                        }
                        catch (IOException)
                        {
                            continue;
                        }
                    }
                    
                    // Check if file exists before parsing
                    if (File.Exists(filePath))
                    {
                        try
                        {
                            var jsonContent = File.ReadAllText(filePath);
                            var parsedData = JsonConvert.DeserializeObject<Dictionary<string, string>>(jsonContent);
                            
                            if (parsedData != null)
                            {
                                // Merge parsedData into dtMetadata
                                foreach (var kvp in parsedData)
                                {
                                    dtMetadata[kvp.Key] = kvp.Value;
                                }
                            }
                        }
                        catch (JsonException ex)
                        {
                            Console.WriteLine($"Error parsing file {filePath}: {ex.Message}");
                        }
                        catch (IOException ex)
                        {
                            Console.WriteLine($"Error reading file {filePath}: {ex.Message}");
                        }
                    }
                    else
                    {
                        //Console.WriteLine($"File does not exist: {filePath}");
                    }
                }
                catch (Exception ex)
                {
                    Console.WriteLine($"Exception: {ex.Message}");
                }
            }
            
            return dtMetadata;
        }
        
        /// <summary>
        /// Get span and trace IDs from OneAgent SDK
        /// </summary>
        /// <returns>Dictionary containing span and trace IDs</returns>
        public static Dictionary<string, string> GetSpanAndTraceIds()
        {
            var ids = new Dictionary<string, string>();
            
            try
            {
                var oneAgentSdk = OneAgentSdkFactory.CreateInstance();
                var traceContext = oneAgentSdk.TraceContextInfo;
                
                if (traceContext.IsValid)
                {
                    ids["spanId"] = traceContext.SpanId ?? "";
                    ids["traceId"] = traceContext.TraceId ?? "";
                }

            }
            catch (Exception ex)
            {
                Console.WriteLine($"Error getting span/trace IDs: {ex.Message}");
                ids["spanId"] = "n";
                ids["traceId"] = "";
            }
            
            return ids;
        }
        
        /// <summary>
        /// Format metadata in the requested format: [!dt key1=value1, key2=value2, key3=value3,key4=value4]
        /// </summary>
        /// <param name="metadata">Dictionary containing metadata</param>
        /// <returns>Formatted string or empty string if no metadata</returns>
        public static string FormatMetadataAsString(Dictionary<string, string> metadata, Dictionary<string, string> traceIds)
        {
            if (metadata.Count == 0)
            {
                return ""; // Empty string when no metadata
            }
            
            var pairs = new List<string>();
            foreach (var kvp in metadata)
            {
                pairs.Add($"{kvp.Key}={kvp.Value}");
            }

            foreach (var kvp in traceIds)
            {
                pairs.Add($"{kvp.Key}={kvp.Value}");
            }

            return $"[!dt {string.Join(", ", pairs)}]";
        }
        
        /// <summary>
        /// Main entry point
        /// </summary>
        /// <param name="args">Command line arguments</param>
        public static void Main(string[] args)
        {
            try
            {
                // Get span and trace IDs
                var traceIds = GetSpanAndTraceIds();
                if (traceIds.Count > 0)
                {
                    Console.WriteLine($"Span ID: {traceIds["spanId"]}");
                    Console.WriteLine($"Trace ID: {traceIds["traceId"]}");
                }

                Dictionary<string, string> dtMetadata = new Dictionary<string, string>();

                // Only read files if metadata is empty
                if (dtMetadata.Count == 0)
                {
                    dtMetadata = GetMetadataFromFiles();
                }
            
                Console.WriteLine($"Meta data: {{{string.Join(", ", dtMetadata.Select(kvp => $"{kvp.Key}: {kvp.Value}"))}}}");
                Console.WriteLine(FormatMetadataAsString(dtMetadata, traceIds));
                
                // Sleep for 5 minutes (300,000 milliseconds)
                Console.WriteLine("Sleeping for 5 minutes...");
                Thread.Sleep(300000);
                Console.WriteLine("Sleep completed.");
            }
            catch (Exception ex)
            {
                Console.WriteLine($"Error in main: {ex.Message}");
            }
        }
    }
}