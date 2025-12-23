#ifndef CALCULATOR_TOOL_H
#define CALCULATOR_TOOL_H

#include <string>

#include "tool.h"

class CalculatorTool : public Tool {
public:
    CalculatorTool();

    // Override the forward method
    std::any forward(const nlohmann::json& args) override;

private:
    double evaluate_expression(const std::string& expression);
};

#endif  // CALCULATOR_TOOL_H
