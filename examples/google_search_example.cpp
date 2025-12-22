#include "../src/lib/headers/google_search_tool.h"
#include <iostream>
#include <exception>

int main() {
    try {
        GoogleSearchTool search_tool("serper");
        
        std::cout << "Tool Name: " << search_tool.get_name() << std::endl;
        std::cout << "Description: " << search_tool.get_description() << std::endl;
        std::cout << "\n" << search_tool.to_string() << std::endl;
        
        nlohmann::json args = {
            {"query", "C++ best practices 2024"}
        };
        
        std::cout << "\nPerforming search for: " << args["query"] << std::endl;
        std::cout << "-----------------------------------\n" << std::endl;
        
        std::any result = search_tool(args);
        std::string search_results = std::any_cast<std::string>(result);
        
        std::cout << search_results << std::endl;
        
        nlohmann::json args_with_year = {
            {"query", "artificial intelligence"},
            {"filter_year", 2023}
        };
        
        std::cout << "\n\nPerforming search with year filter..." << std::endl;
        std::cout << "-----------------------------------\n" << std::endl;
        
        result = search_tool(args_with_year);
        search_results = std::any_cast<std::string>(result);
        
        std::cout << search_results << std::endl;
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}
