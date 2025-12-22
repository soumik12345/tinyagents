#include "headers/tool.h"
#include <sstream>

// Constructor with parameters
Tool::Tool(const std::string& name, 
           const std::string& description,
           const std::map<std::string, nlohmann::json>& inputs,
           const std::string& output_type)
    : name(name), description(description), inputs(inputs), output_type(output_type) {}

// Getters
std::string Tool::get_name() const {
    return name;
}

std::string Tool::get_description() const {
    return description;
}

std::map<std::string, nlohmann::json> Tool::get_inputs() const {
    return inputs;
}

std::string Tool::get_output_type() const {
    return output_type;
}

// Setters
void Tool::set_name(const std::string& name) {
    this->name = name;
}

void Tool::set_description(const std::string& description) {
    this->description = description;
}

void Tool::set_inputs(const std::map<std::string, nlohmann::json>& inputs) {
    this->inputs = inputs;
}

void Tool::set_output_type(const std::string& output_type) {
    this->output_type = output_type;
}

// Call operator - invokes forward
std::any Tool::operator()(const nlohmann::json& args) {
    return forward(args);
}

// Convert tool to JSON schema format
nlohmann::json Tool::to_json_schema() const {
    nlohmann::json schema;
    schema["type"] = "function";
    schema["function"]["name"] = name;
    schema["function"]["description"] = description;
    
    // Build parameters schema
    nlohmann::json parameters;
    parameters["type"] = "object";
    parameters["properties"] = nlohmann::json::object();
    nlohmann::json required = nlohmann::json::array();
    
    for (const auto& [param_name, param_info] : inputs) {
        parameters["properties"][param_name] = param_info;
        // Add to required if not explicitly marked as optional
        if (!param_info.contains("optional") || !param_info["optional"].get<bool>()) {
            required.push_back(param_name);
        }
    }
    
    if (!required.empty()) {
        parameters["required"] = required;
    }
    
    schema["function"]["parameters"] = parameters;
    
    return schema;
}

// Get tool information as string
std::string Tool::to_string() const {
    std::ostringstream oss;
    oss << "Tool: " << name << "\n";
    oss << "Description: " << description << "\n";
    oss << "Inputs:\n";
    for (const auto& [param_name, param_info] : inputs) {
        oss << "  - " << param_name << ": " << param_info.dump() << "\n";
    }
    oss << "Output Type: " << output_type << "\n";
    return oss.str();
}
