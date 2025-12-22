#ifndef TOOL_H
#define TOOL_H

#include <string>
#include <map>
#include <functional>
#include <nlohmann/json.hpp>
#include <any>

class Tool {
protected:
    std::string name;
    std::string description;
    std::map<std::string, nlohmann::json> inputs;
    std::string output_type;

public:
    Tool() = default;
    virtual ~Tool() = default;

    // Constructor with parameters
    Tool(const std::string& name, 
         const std::string& description,
         const std::map<std::string, nlohmann::json>& inputs,
         const std::string& output_type);

    // Getters
    std::string get_name() const;
    std::string get_description() const;
    std::map<std::string, nlohmann::json> get_inputs() const;
    std::string get_output_type() const;

    // Setters
    void set_name(const std::string& name);
    void set_description(const std::string& description);
    void set_inputs(const std::map<std::string, nlohmann::json>& inputs);
    void set_output_type(const std::string& output_type);

    // Core method to be overridden by subclasses
    virtual std::any forward(const nlohmann::json& args) = 0;

    // Call operator - invokes forward
    std::any operator()(const nlohmann::json& args);

    // Convert tool to JSON schema format
    nlohmann::json to_json_schema() const;

    // Get tool information as string
    std::string to_string() const;
};

#endif // TOOL_H
