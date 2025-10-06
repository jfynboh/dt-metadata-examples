# Metadata Examples

A comprehensive collection of educational programming examples demonstrating Dynatrace enrichment metadata extraction across multiple languages and platforms.

## 📁 Project Structure
## 🧪 Testing and Validation

Each example includes testing and validation:

```bash
# Consistent Make interface (from within each language directory)
make test          # Run language-specific tests/validation

# Language-specific testing
cd examples/golang && go test -v                    # Go unit tests
cd examples/nodejs && npm test                      # JavaScript tests
cd examples/java && mvn test                        # Java unit tests  
cd examples/python && python -m py_compile example.py # Python syntax check
cd examples/dotnet && dotnet build                  # C# compilation test
cd examples/cpp && make build                       # C++ compilation test
cd examples/php && php -l example.php               # PHP syntax check

# Environment validation
cd examples/php && ./validate.sh                   # PHP environment check
cd examples/dotnet && ./run.sh                     # .NET availability check
cd examples/cpp && ./run.sh                        # C++ compiler check
```amples/
├── examples/                # Source code examples
│   ├── golang/              # Go language examples
│   │   ├── example.go       # Main Go example
│   │   ├── example_test.go  # Test file
│   │   ├── go.mod          # Go module configuration
│   │   ├── go.sum          # Go dependencies
│   │   ├── Makefile        # Build and run targets
│   │   ├── run.sh          # Shell script wrapper
│   │   ├── run_example.py  # Python wrapper
│   │   └── README.md       # Go-specific documentation
│   ├── nodejs/             # Node.js/JavaScript examples
│   │   ├── example.js      # Main Node.js example
│   │   ├── test.js         # Test file
│   │   ├── package.json    # Node.js package configuration
│   │   ├── Makefile        # Build and run targets
│   │   ├── run.sh          # Shell script wrapper
│   │   ├── run_example.py  # Python wrapper
│   │   └── README.md       # Node.js-specific documentation
│   ├── java/               # Java examples
│   │   ├── src/main/java/com/dynatrace/metadata/
│   │   │   └── Example.java # Main Java example
│   │   ├── pom.xml         # Maven project configuration
│   │   ├── Makefile        # Build and run targets
│   │   └── README.md       # Java-specific documentation
│   ├── python/             # Python examples
│   │   ├── example.py      # Main Python example (executable)
│   │   ├── requirements.txt # Python dependencies
│   │   ├── Makefile        # Build and run targets
│   │   └── README.md       # Python-specific documentation
│   ├── dotnet/             # C#/.NET examples
│   │   ├── Program.cs      # Main C# example
│   │   ├── MetadataExample.csproj # .NET project file
│   │   ├── Makefile        # Build and run targets
│   │   ├── run.sh          # Shell script wrapper
│   │   └── README.md       # .NET-specific documentation
│   ├── cpp/                # C++ examples
│   │   ├── example.cpp     # Main C++ example
│   │   ├── json.hpp        # JSON library (header-only)
│   │   ├── CMakeLists.txt  # CMake configuration
│   │   ├── Makefile        # Build and run targets
│   │   ├── run.sh          # Shell script wrapper
│   │   └── README.md       # C++-specific documentation
│   └── php/                # PHP examples
│       ├── example.php     # Main PHP example (executable)
│       ├── composer.json   # Composer configuration
│       ├── Makefile        # Build and run targets
│       ├── run.sh          # Shell script wrapper
│       ├── validate.sh     # Environment validation
│       └── README.md       # PHP-specific documentation
└── README.md               # This file
```

## 🚀 Languages Covered

- **Go** - OneAgent SDK integration for span/trace IDs + file-based metadata reading
- **Node.js/JavaScript** - OneAgent SDK integration for span/trace IDs + JSON parsing
- **Java** - OneAgent SDK integration for span/trace IDs + Maven project with Jackson JSON
- **Python** - OneAgent SDK integration for span/trace IDs + standard library implementation  
- **C#/.NET** - OneAgent SDK integration for span/trace IDs + .NET 8.0 with Newtonsoft.Json
- **C++** - OneAgent SDK for C integration for span/trace IDs + modern C++17 with nlohmann/json
- **PHP** - OneAgent API + environment variables for trace context + built-in JSON functions

## 📚 Features Covered

### Dynatrace Integration
- **Span and Trace ID retrieval** - Active trace context from OneAgent SDK across all languages
- **File-based metadata reading** - Reading from standard Dynatrace locations
- **JSON parsing** - Robust JSON parsing with error handling across all languages
- **Formatted output** - Consistent formatting: `[!dt key1=value1, key2=value2, ...]`
- **Error handling** - Graceful handling of missing files, parsing errors, and SDK unavailability
- **Cross-platform paths** - Support for both Unix and Windows file paths

### Multiple Execution Methods
- **Direct execution** - Run with native language tools (`go run`, `node`, `python`, `php`, `dotnet run`, etc.)
- **Build systems** - Language-specific build systems (Maven, CMake, Make, Composer)
- **Shell scripts** - Cross-platform shell wrappers with environment validation
- **Make targets** - Consistent Makefile interface across all languages
- **Package managers** - npm, Maven, NuGet, Composer, pip integration
- **Testing** - Syntax validation and functional testing

### Cross-Platform Support
- **macOS, Linux, Windows** - All wrappers designed for cross-platform compatibility
- **Multiple Node.js/Go versions** - Version checking and compatibility
- **Environment detection** - Automatic tool detection and setup

## 🛠️ Getting Started

### Prerequisites

Choose the language(s) you want to run:

- **Go 1.19+** (for Go examples)
- **Node.js 14.0.0+** (for JavaScript examples)  
- **Java 11+** and **Maven 3.6+** (for Java examples)
- **Python 3.6+** (for Python examples)
- **.NET 8.0+** (for C# examples)
- **C++17 compiler** (GCC 8+, Clang 7+, MSVC 2019+) and **CMake 3.16+** (for C++ examples)
- **PHP 7.4+** (for PHP examples)
- **Make** (optional, for consistent Makefile interface across all languages)

### Quick Start

1. **Clone this repository**
   ```bash
   git clone <repository-url>
   cd enrichment-examples
   ```

2. **Navigate to the language example you want to try**
   ```bash
   cd examples/golang     # for Go examples
   cd examples/nodejs     # for JavaScript examples
   cd examples/java       # for Java examples
   cd examples/python     # for Python examples
   cd examples/dotnet     # for C#/.NET examples
   cd examples/cpp        # for C++ examples
   cd examples/php        # for PHP examples
   ```

3. **Run using any of the available methods**
   ```bash
   # Direct execution (vary by language)
   go run example.go         # Go
   node example.js           # JavaScript
   mvn exec:java             # Java (Maven)
   python3 example.py        # Python
   dotnet run                # C#/.NET
   ./example                 # C++ (after compilation)
   php example.php           # PHP
   
   # Using Make (consistent across all languages)
   make build                # Build (where applicable)
   make run                  # Build and run
   make test                 # Run tests/validation
   
   # Using shell wrappers
   ./run.sh                  # Shell script (most languages)
   
   # Using package managers
   npm start                 # JavaScript (npm)
   mvn clean compile         # Java (Maven)
   dotnet build              # C#/.NET
   cmake --build build       # C++ (CMake)
   composer install          # PHP (Composer)
   ```

## 📖 How to Use This Repository

Each language directory contains:
- **Main example** - Core implementation demonstrating metadata extraction
- **Build configuration** - Language-specific build files (go.mod, pom.xml, package.json, etc.)
- **Makefile** - Consistent interface with `build`, `run`, `test`, `clean` targets
- **Documentation** - Language-specific setup and usage instructions
- **Shell scripts** - Cross-platform execution helpers with environment validation
- **Test/validation** - Syntax checking and functional validation

## 🔄 Common Workflow

All examples follow the same logical workflow:

1. **Retrieve active span and trace IDs** from Dynatrace OneAgent SDK

2. **Read metadata files** from three standard locations:
   - `dt_metadata_e617c525669e072eebe3d0f08212e8f2.json` (indirect path)
   - `/var/lib/dynatrace/enrichment/dt_metadata.json` (direct path)  
   - `/var/lib/dynatrace/enrichment/dt_host_metadata.json` (direct path)

3. **Parse JSON content** and merge all metadata into a single structure

4. **Output in multiple formats**:
   - Span ID and Trace ID (for active tracing)
   - Raw format (language-specific: map, object, dictionary, etc.)
   - Standardized format: `[!dt key1=value1, key2=value2, ...]`

5. **Sleep for 5 minutes** to allow OneAgent attachment and monitoring

## 🎯 Example Output

When OneAgent is active and metadata files are present, you'll see output like:
```
Span ID: 1234567890abcdef
Trace ID: fedcba0987654321abcd
Meta data: {dt.entity.host: HOST-B4520359969BA56C, dt.entity.host_group: HOST_GROUP-068D7560A93260D5, dt.host_group.id: sandbox, host.name: test}
[!dt dt.entity.host=HOST-B4520359969BA56C, dt.entity.host_group=HOST_GROUP-068D7560A93260D5, dt.host_group.id=sandbox, host.name=test]
Sleeping for 5 minutes...
```
```
Meta data: {dt.entity.host: HOST-B4520359969BA56C, dt.entity.host_group: HOST_GROUP-068D7560A93260D5, dt.host_group.id: sandbox, host.name: test}
[!dt dt.entity.host=HOST-B4520359969BA56C, dt.entity.host_group=HOST_GROUP-068D7560A93260D5, dt.host_group.id=sandbox, host.name=test]
Sleeping for 5 minutes...
```

When OneAgent is not active or metadata files are not present:
```
Span ID: not-available
Trace ID: not-available
Meta data: {}

Sleeping for 5 minutes...
```
```
Meta data: {}

Sleeping for 5 minutes...
```

## � Testing

Each example includes comprehensive tests:

```bash
# Go tests
cd examples/golang && go test -v

# Node.js tests  
cd examples/nodejs && node test.js
# or
cd examples/nodejs && npm test

# Using Make
make test  # (from within each language directory)
```

## 🔧 Development

## 🏗️ Architecture and Standards

### Language Implementation Standards

All language examples follow consistent patterns:

1. **Core Functions**:
   - `getMetadataFromFiles()` - Read and parse metadata from files
   - `formatMetadataAsString()` - Format output as `[!dt key=value, ...]`
   - `main()` - Main execution with error handling

2. **File Handling**:
   - Check file existence before reading
   - Handle both direct paths (`/var/lib/...`) and indirect paths (path from file)
   - Robust error handling for missing files and JSON parsing errors

3. **Build System Integration**:
   - `Makefile` with standard targets: `build`, `run`, `test`, `clean`
   - Language-specific build files (go.mod, pom.xml, package.json, etc.)
   - Shell scripts for environment validation

4. **Output Consistency**:
   - Same metadata file locations across all languages
   - Consistent log format showing file processing
   - Identical formatted output format
   - 5-minute sleep for monitoring

### Adding New Languages

To add support for another language:

1. **Create directory structure** under `examples/new-language/`
2. **Implement core functionality**:
   - Metadata file reading (3 standard locations)
   - JSON parsing with error handling
   - Output formatting
3. **Add build integration**:
   - Language-specific build configuration
   - Makefile with standard targets
   - Shell script wrapper
4. **Create documentation**:
   - README.md with setup and usage instructions
   - Update this main README.md

### Technology Choices

Each language uses idiomatic approaches:
- **Go**: Standard library with `encoding/json` and `os` packages
- **JavaScript**: Node.js with `fs` and built-in JSON parsing
- **Java**: Maven project with Jackson for JSON parsing
- **Python**: Standard library only (`json`, `pathlib`, `os`)
- **C#/.NET**: .NET 8.0 with Newtonsoft.Json
- **C++**: OneAgent SDK for C with modern C++17 and nlohmann/json header-only library
- **PHP**: Built-in functions (`json_decode`, `file_exists`, `file_get_contents`)

## �🤝 Contributing

Feel free to add new language examples, improve existing code, or enhance documentation. Each contribution should maintain the established wrapper patterns and testing standards.

## 📄 License

This project is licensed under the MIT License - see the `LICENSE` file for details.