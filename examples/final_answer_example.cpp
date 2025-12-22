#include "../src/lib/headers/final_answer_tool.h"
#include <iostream>
#include <exception>

int main() {
    try {
        FinalAnswerTool final_answer_tool;
        
        std::cout << "Tool Name: " << final_answer_tool.get_name() << std::endl;
        std::cout << "Description: " << final_answer_tool.get_description() << std::endl;
        std::cout << "\n" << final_answer_tool.to_string() << std::endl;
        
        nlohmann::json args_string = {
            {"answer", "The capital of France is Paris."}
        };
        
        std::cout << "\nExample 1: String answer" << std::endl;
        std::cout << "-----------------------------------" << std::endl;
        
        std::any result = final_answer_tool(args_string);
        nlohmann::json answer = std::any_cast<nlohmann::json>(result);
        std::cout << "Answer: " << answer << std::endl;
        
        nlohmann::json args_number = {
            {"answer", 42}
        };
        
        std::cout << "\nExample 2: Numeric answer" << std::endl;
        std::cout << "-----------------------------------" << std::endl;
        
        result = final_answer_tool(args_number);
        answer = std::any_cast<nlohmann::json>(result);
        std::cout << "Answer: " << answer << std::endl;
        
        nlohmann::json args_object = {
            {"answer", {
                {"status", "success"},
                {"data", {
                    {"name", "John Doe"},
                    {"age", 30},
                    {"city", "New York"}
                }}
            }}
        };
        
        std::cout << "\nExample 3: Object answer" << std::endl;
        std::cout << "-----------------------------------" << std::endl;
        
        result = final_answer_tool(args_object);
        answer = std::any_cast<nlohmann::json>(result);
        std::cout << "Answer: " << answer.dump(2) << std::endl;
        
        nlohmann::json args_array = {
            {"answer", {"apple", "banana", "cherry"}}
        };
        
        std::cout << "\nExample 4: Array answer" << std::endl;
        std::cout << "-----------------------------------" << std::endl;
        
        result = final_answer_tool(args_array);
        answer = std::any_cast<nlohmann::json>(result);
        std::cout << "Answer: " << answer << std::endl;
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}
