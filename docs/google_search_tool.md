# GoogleSearchTool

A C++ implementation of the GoogleSearchTool from smolagents, providing web search capabilities using either SerpAPI or Serper API.

## Overview

The `GoogleSearchTool` class is a subclass of the `Tool` base class that performs Google web searches and returns formatted search results.

## Features

- Supports two search providers:
  - **SerpAPI** (default): Uses `SERPAPI_API_KEY` environment variable
  - **Serper**: Uses `SERPER_API_KEY` environment variable
- Optional year filtering for search results
- Returns formatted search results with titles, links, dates, sources, and snippets
- Full integration with the tinyagents Tool interface

## Usage

### Prerequisites

1. Obtain an API key from one of the supported providers:
   - SerpAPI: [Sign up here](https://serpapi.com/users/sign_up)
   - Serper: [Sign up here](https://serper.dev/signup)

2. Set the appropriate environment variable:
   ```bash
   # For SerpAPI
   export SERPAPI_API_KEY="your_api_key_here"
   
   # For Serper
   export SERPER_API_KEY="your_api_key_here"
   ```

### Basic Example

```cpp
#include "headers/google_search_tool.h"
#include <iostream>

int main() {
    // Create a GoogleSearchTool instance (default provider is "serpapi")
    GoogleSearchTool search_tool("serper");
    
    // Prepare search arguments
    nlohmann::json args = {
        {"query", "C++ best practices"}
    };
    
    // Perform the search
    std::any result = search_tool(args);
    std::string search_results = std::any_cast<std::string>(result);
    
    std::cout << search_results << std::endl;
    
    return 0;
}
```

### Search with Year Filter

```cpp
nlohmann::json args = {
    {"query", "artificial intelligence"},
    {"filter_year", 2023}
};

std::any result = search_tool(args);
std::string search_results = std::any_cast<std::string>(result);
```

## Tool Specification

### Name
`web_search`

### Description
Performs a google web search for your query then returns a string of the top search results.

### Inputs

| Parameter | Type | Required | Description |
|-----------|------|----------|-------------|
| `query` | string | Yes | The search query to perform |
| `filter_year` | integer | No | Optionally restrict results to a certain year |

### Output Type
`string` - Formatted markdown string containing search results

## Output Format

The tool returns search results in the following markdown format:

```markdown
## Search Results

0. [Result Title](https://example.com/result1)
Date published: 2024-01-15
Source: Example Source
Result snippet text...

1. [Another Result](https://example.com/result2)
Date published: 2024-01-10
Another snippet...
```

## Error Handling

The tool throws exceptions in the following cases:

- Missing API key environment variable
- Missing required `query` argument
- HTTP request failures
- No search results found
- Invalid JSON responses

## Building

The GoogleSearchTool is automatically included when building the tinyagents project:

```bash
mkdir -p build
cd build
cmake ..
make
```

To run the example:

```bash
./google_search_example
```

## Dependencies

- libcurl: For making HTTP requests
- nlohmann/json: For JSON parsing
- OpenSSL: For secure connections

## Implementation Details

The GoogleSearchTool:
- Inherits from the `Tool` base class
- Implements the `forward()` method for executing searches
- Uses libcurl for HTTP requests
- Supports both SerpAPI and Serper API endpoints
- Handles URL encoding for query parameters
- Parses JSON responses and formats results as markdown
