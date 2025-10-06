using System;
using System.Collections.Generic;
using System.IO;
using System.Linq;
using System.Threading;
using Newtonsoft.Json;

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
        /// Format metadata in the requested format: [!dt key1=value1, key2=value2, key3=value3,key4=value4]
        /// </summary>
        /// <param name="metadata">Dictionary containing metadata</param>
        /// <returns>Formatted string or empty string if no metadata</returns>
        public static string FormatMetadataAsString(Dictionary<string, string> metadata)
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
                var dtMetadata = GetMetadataFromFiles();
                Console.WriteLine($"Meta data: {{{string.Join(", ", dtMetadata.Select(kvp => $"{kvp.Key}: {kvp.Value}"))}}}");
                Console.WriteLine(FormatMetadataAsString(dtMetadata));
                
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