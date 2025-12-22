# Tool Class Implementation

This document describes the C++ implementation of the `Tool` class from smolagents.

## Overview

The `Tool` class is an abstract base class that provides a framework for creating tools that can be used by AI agents. It follows the design pattern from the Python smolagents library.

## Class Structure

### Base Class: `Tool`

Located in `src/lib/headers/tool.h` and `src/lib/tool.cpp`

#### Attributes

- **name** (`std::string`): The name of the tool
- **description** (`std::string`): A description of what the tool does
- **inputs** (`std::map<std::string, nlohmann::json>`): Dictionary defining input parameters with their types and descriptions
- **output_type** (`std::string`): The type of output the tool produces

#### Methods

- **forward(const nlohmann::json& args)**: Pure virtual method that must be implemented by subclasses. Contains the actual tool logic.
- **operator()(const nlohmann::json& args)**: Call operator that invokes `forward()`
- **to_json_schema()**: Converts the tool to OpenAI function calling JSON schema format
- **to_string()**: Returns a string representation of the tool
- **Getters/Setters**: For all attributes

## Creating a Custom Tool

To create a custom tool, subclass `Tool` and implement the `forward()` method:

```cpp
#include "tool.h"

class MyCustomTool : public Tool {
public:
    MyCustomTool() {
        name = "my_custom_tool";
        description = "Description of what this tool does";
        
        inputs = {
            {"param1", {
                {"type", "string"},
                {"description", "Description of param1"}
            }},
            {"param2", {
                {"type", "number"},
                {"description", "Description of param2"}
            }}
        };
        
        output_type = "string";
    }
    
    std::any forward(const nlohmann::json& args) override {
        // Your tool logic here
        std::string param1 = args["param1"].get<std::string>();
        double param2 = args["param2"].get<double>();
        
        // Process and return result
        return std::string("Result");
    }
};
```

## Example: CalculatorTool

The `CalculatorTool` is a concrete implementation that demonstrates the Tool pattern:

```cpp
CalculatorTool calc_tool;

// Use the tool
nlohmann::json args = {{"expression", "2 + 3 * 4"}};
std::any result = calc_tool(args);
double value = std::any_cast<double>(result);

std::cout << "Result: " << value << std::endl; // Output: Result: 14
```

## Supported Input/Output Types

Following Pydantic formats, the following types are supported:
- `"string"`
- `"boolean"`
- `"integer"`
- `"number"`
- `"array"`
- `"object"`
- `"any"`
- `"null"`

## JSON Schema Format

The `to_json_schema()` method generates OpenAI-compatible function calling schemas:

```json
{
  "type": "function",
  "function": {
    "name": "calculator",
    "description": "Performs basic arithmetic calculations",
    "parameters": {
      "type": "object",
      "properties": {
        "expression": {
          "type": "string",
          "description": "The mathematical expression to evaluate"
        }
      },
      "required": ["expression"]
    }
  }
}
```

## Integration with OpenAIModel

Tools can be passed to the OpenAIModel for function calling:

```cpp
CalculatorTool calc_tool;
nlohmann::json tool_schema = calc_tool.to_json_schema();

// Pass to OpenAIModel for function calling
// (Implementation depends on your agent setup)
```

## Best Practices

1. **Clear Naming**: Use descriptive names that indicate what the tool does
2. **Detailed Descriptions**: Provide clear descriptions for the tool and all parameters
3. **Type Safety**: Always validate input types in the `forward()` method
4. **Error Handling**: Use exceptions for invalid inputs or runtime errors
5. **Self-Contained**: Keep all logic within the tool class or its methods

## Differences from Python Implementation

1. **Type System**: Uses `std::any` for flexible return types instead of Python's dynamic typing
2. **JSON Handling**: Uses nlohmann/json library for JSON operations
3. **No Decorators**: C++ doesn't support decorators, so tools must be created as classes
4. **Memory Management**: Uses RAII and smart pointers where appropriate
