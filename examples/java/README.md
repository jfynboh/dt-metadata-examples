# Java Metadata Example

This is a Java example that demonstrates reading Dynatrace metadata from various files.

## Prerequisites

- Java 11 or higher
- Maven 3.6 or higher

## Building

```bash
mvn clean compile
```

## Running

```bash
mvn exec:java
```

Or build and run with Make:

```bash
make build
make run
```

## Project Structure

```
src/
├── main/
│   └── java/
│       └── com/
│           └── dynatrace/
│               └── metadata/
│                   └── Example.java
├── pom.xml
├── README.md
└── Makefile
```

## Dependencies

- Jackson Databind: For JSON parsing
- Java 11+ standard libraries

## Functionality

The application:
1. Reads metadata from three potential sources:
   - `dt_metadata_e617c525669e072eebe3d0f08212e8f2.json`
   - `/var/lib/dynatrace/enrichment/dt_metadata.json`
   - `/var/lib/dynatrace/enrichment/dt_host_metadata.json`

2. Parses JSON content and merges all metadata

3. Outputs metadata in two formats:
   - Raw map format
   - Formatted string: `[!dt key1=value1, key2=value2, ...]`

4. Sleeps for 5 minutes to allow OneAgent attachment