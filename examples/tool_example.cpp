#include "../src/lib/headers/calculator_tool.h"
#include <iostream>
#include <iomanip>

int main() {
    try {
        // Create a calculator tool instance
        CalculatorTool calc_tool;
        
        // Display tool information
        std::cout << "=== Tool Information ===" << std::endl;
        std::cout << calc_tool.to_string() << std::endl;
        
        // Display JSON schema
        std::cout << "\n=== JSON Schema ===" << std::endl;
        std::cout << std::setw(2) << calc_tool.to_json_schema() << std::endl;
        
        // Test the calculator tool with different expressions
        std::cout << "\n=== Calculator Tests ===" << std::endl;
        
        std::vector<std::string> test_expressions = {
            "2 + 3",
            "10 - 4",
            "5 * 6",
            "20 / 4",
            "2 + 3 * 4",
            "(2 + 3) * 4",
            "10 + 5 * 2 - 3",
            "100 / (2 + 3)"
        };
        
        for (const auto& expr : test_expressions) {
            nlohmann::json args = {{"expression", expr}};
            
            // Call the tool using operator()
            std::any result = calc_tool(args);
            double value = std::any_cast<double>(result);
            
            std::cout << expr << " = " << value << std::endl;
        }
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}
