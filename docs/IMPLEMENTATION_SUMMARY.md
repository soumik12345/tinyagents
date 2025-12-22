# C++ Implementation Summary

This document summarizes the C++ implementations of smolagents components.

## Implemented Components

### 1. OpenAIModel (`src/lib/openai_model.cpp`, `src/lib/headers/openai_model.h`)

A C++ implementation of the OpenAI-compatible model client from smolagents.

**Features:**
- Connects to any OpenAI-compatible API server (OpenAI, OpenRouter, Together, etc.)
- Supports customizable parameters (temperature, max_tokens, top_p)
- HTTP requests via libcurl
- JSON handling via nlohmann/json
- Configurable API base URL, API key, organization, and project

**Usage Example:**
```cpp
OpenAIModel model(
    "gpt-4o",                              // model_id
    api_key,                               // api_key
    "https://openrouter.ai/api/v1"        // api_base
);

model.set_temperature(0.7);
model.set_max_tokens(1000);

std::vector<nlohmann::json> messages = {
    {{"role", "user"}, {"content", "Hello, how are you?"}}
};

std::string response = model.generate(messages);
```

### 2. Tool Base Class (`src/lib/tool.cpp`, `src/lib/headers/tool.h`)

An abstract base class for creating tools that can be used by AI agents.

**Features:**
- Abstract base class with pure virtual `forward()` method
- Automatic JSON schema generation for OpenAI function calling
- Support for multiple input/output types
- Call operator for convenient invocation
- String representation for debugging

**Key Attributes:**
- `name`: Tool identifier
- `description`: What the tool does
- `inputs`: Parameter definitions with types and descriptions
- `output_type`: Return type specification

**Creating Custom Tools:**
```cpp
class MyTool : public Tool {
public:
    MyTool() {
        name = "my_tool";
        description = "Tool description";
        inputs = {
            {"param", {
                {"type", "string"},
                {"description", "Parameter description"}
            }}
        };
        output_type = "string";
    }
    
    std::any forward(const nlohmann::json& args) override {
        // Tool implementation
        return std::string("result");
    }
};
```

### 3. CalculatorTool (`src/lib/calculator_tool.cpp`, `src/lib/headers/calculator_tool.h`)

A concrete example tool that performs arithmetic calculations.

**Features:**
- Evaluates mathematical expressions
- Supports +, -, *, /, and parentheses
- Proper operator precedence
- Expression parsing using two-stack algorithm

**Usage Example:**
```cpp
CalculatorTool calc;
nlohmann::json args = {{"expression", "2 + 3 * 4"}};
std::any result = calc(args);
double value = std::any_cast<double>(result);
// value = 14
```

## Project Structure

```
tinyagents/
├── src/
│   ├── lib/
│   │   ├── headers/
│   │   │   ├── openai_model.h
│   │   │   ├── tool.h
│   │   │   └── calculator_tool.h
│   │   ├── openai_model.cpp
│   │   ├── tool.cpp
│   │   └── calculator_tool.cpp
│   └── main.cpp
├── examples/
│   └── tool_example.cpp
├── docs/
│   ├── TOOL_IMPLEMENTATION.md
│   └── IMPLEMENTATION_SUMMARY.md
└── CMakeLists.txt
```

## Dependencies

- **nlohmann/json**: JSON parsing and serialization (auto-downloaded via FetchContent)
- **libcurl**: HTTP requests for OpenAIModel
- **OpenSSL**: SSL/TLS support for HTTPS
- **C++23**: Modern C++ features

## Build Instructions

```bash
# Configure
cmake -S ./ -B ./build/

# Build
cmake --build ./build --config Debug --target all -j 16

# Run main application
./build/tinyagents

# Run tool example
./build/tool_example
```

## Environment Variables

For OpenAIModel:
```bash
export OPENROUTER_API_KEY="your-api-key-here"
```

## Key Design Decisions

1. **Abstract Base Class Pattern**: Tool uses pure virtual methods for extensibility
2. **std::any for Return Types**: Allows flexible return types similar to Python's dynamic typing
3. **JSON Schema Generation**: Automatic conversion to OpenAI function calling format
4. **RAII**: Proper resource management for HTTP connections
5. **Move Semantics**: Efficient parameter passing in constructors

## Differences from Python smolagents

1. **No Decorators**: C++ doesn't support Python-style decorators, so tools must be classes
2. **Static Typing**: Uses `std::any` and explicit type casting instead of dynamic typing
3. **Manual Memory Management**: Uses RAII and smart pointers where appropriate
4. **Explicit JSON Handling**: Requires nlohmann/json library instead of native dict support

## Future Enhancements

Potential additions:
- Agent base class implementation
- More built-in tools (web search, file operations, etc.)
- Streaming support for OpenAIModel
- Tool collection/registry system
- Async/await support for concurrent tool execution
- Memory/context management for agents
