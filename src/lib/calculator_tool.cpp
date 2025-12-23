#include "headers/calculator_tool.h"

#include <cctype>
#include <cmath>
#include <sstream>
#include <stack>
#include <stdexcept>

CalculatorTool::CalculatorTool() {
    name = "calculator";
    description = "Performs basic arithmetic calculations. Supports +, -, *, /, and parentheses.";

    inputs = {{"expression",
               {{"type", "string"},
                {"description", "The mathematical expression to evaluate (e.g., '2 + 3 * 4')"}}}};

    output_type = "number";
}

std::any CalculatorTool::forward(const nlohmann::json& args) {
    if (!args.contains("expression")) {
        throw std::invalid_argument("Missing required argument: expression");
    }

    std::string expression = args["expression"].get<std::string>();
    double result = evaluate_expression(expression);

    return result;
}

// Simple expression evaluator using two stacks
double CalculatorTool::evaluate_expression(const std::string& expression) {
    std::stack<double> values;
    std::stack<char> ops;

    auto apply_op = [](double a, double b, char op) -> double {
        switch (op) {
            case '+':
                return a + b;
            case '-':
                return a - b;
            case '*':
                return a * b;
            case '/':
                if (b == 0)
                    throw std::runtime_error("Division by zero");
                return a / b;
            default:
                throw std::runtime_error("Invalid operator");
        }
    };

    auto precedence = [](char op) -> int {
        if (op == '+' || op == '-')
            return 1;
        if (op == '*' || op == '/')
            return 2;
        return 0;
    };

    for (size_t i = 0; i < expression.length(); i++) {
        if (std::isspace(expression[i]))
            continue;

        if (std::isdigit(expression[i]) || expression[i] == '.') {
            std::string num_str;
            while (i < expression.length() &&
                   (std::isdigit(expression[i]) || expression[i] == '.')) {
                num_str += expression[i++];
            }
            i--;
            values.push(std::stod(num_str));
        } else if (expression[i] == '(') {
            ops.push(expression[i]);
        } else if (expression[i] == ')') {
            while (!ops.empty() && ops.top() != '(') {
                double b = values.top();
                values.pop();
                double a = values.top();
                values.pop();
                char op = ops.top();
                ops.pop();
                values.push(apply_op(a, b, op));
            }
            if (!ops.empty())
                ops.pop();
        } else if (expression[i] == '+' || expression[i] == '-' || expression[i] == '*' ||
                   expression[i] == '/') {
            while (!ops.empty() && ops.top() != '(' &&
                   precedence(ops.top()) >= precedence(expression[i])) {
                double b = values.top();
                values.pop();
                double a = values.top();
                values.pop();
                char op = ops.top();
                ops.pop();
                values.push(apply_op(a, b, op));
            }
            ops.push(expression[i]);
        }
    }

    while (!ops.empty()) {
        double b = values.top();
        values.pop();
        double a = values.top();
        values.pop();
        char op = ops.top();
        ops.pop();
        values.push(apply_op(a, b, op));
    }

    return values.top();
}
