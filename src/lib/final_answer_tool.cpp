#include "headers/final_answer_tool.h"
#include <stdexcept>

FinalAnswerTool::FinalAnswerTool() {
    name = "final_answer";
    description = "Provides a final answer to the given problem.";
    
    inputs = {
        {"answer", {
            {"type", "any"},
            {"description", "The final answer to the problem"}
        }}
    };
    
    output_type = "any";
}

std::any FinalAnswerTool::forward(const nlohmann::json& args) {
    if (!args.contains("answer")) {
        throw std::invalid_argument("Missing required argument: answer");
    }
    
    return args["answer"];
}
