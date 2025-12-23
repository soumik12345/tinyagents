#include "../src/lib/headers/multi_step_agent.h"
#include "../src/lib/headers/calculator_tool.h"
#include "../src/lib/headers/google_search_tool.h"
#include <iostream>
#include <memory>

void print_separator() {
    std::cout << "\n" << std::string(80, '=') << "\n" << std::endl;
}

void action_step_callback(std::shared_ptr<MemoryStep> step, MultiStepAgent* agent) {
    auto action_step = std::dynamic_pointer_cast<ActionStep>(step);
    if (action_step) {
        std::cout << "\n[Callback] Action Step " << action_step->step_number << " completed" << std::endl;
        std::cout << "[Callback] Duration: " << action_step->timing.duration() << " seconds" << std::endl;
        
        if (!action_step->observations.empty()) {
            std::cout << "[Callback] Observations: " 
                      << action_step->observations.substr(0, 100) << "..." << std::endl;
        }
    }
}

void planning_step_callback(std::shared_ptr<MemoryStep> step, MultiStepAgent* agent) {
    auto planning_step = std::dynamic_pointer_cast<PlanningStep>(step);
    if (planning_step) {
        std::cout << "\n[Callback] Planning Step completed" << std::endl;
        std::cout << "[Callback] Plan: " << planning_step->plan << std::endl;
    }
}

int main() {
    try {
        const char* api_key_env = std::getenv("OPENROUTER_API_KEY");
        if (!api_key_env) {
            std::cerr << "Error: OPENROUTER_API_KEY environment variable not set" << std::endl;
            return 1;
        }

        print_separator();
        std::cout << "MultiStepAgent Example - Tool Calling Agent" << std::endl;
        print_separator();

        auto model = std::make_shared<OpenAIModel>(
            "gpt-4o",
            api_key_env,
            "https://openrouter.ai/api/v1"
        );
        model->set_temperature(0.7);
        model->set_max_tokens(2000);

        std::vector<std::shared_ptr<Tool>> tools;
        tools.push_back(std::make_shared<CalculatorTool>());

        auto agent = std::make_shared<ToolCallingAgent>(
            model,
            tools,
            "",
            10,
            3,
            true
        );

        agent->register_step_callback("ActionStep", action_step_callback);
        agent->register_step_callback("PlanningStep", planning_step_callback);

        std::string task = "What is the result of (15 + 27) * 3 - 8? Please use the calculator tool.";
        
        std::cout << "Task: " << task << std::endl;
        print_separator();

        auto result = agent->run(task);

        print_separator();
        std::cout << "Final Result: ";
        try {
            if (result.type() == typeid(std::string)) {
                std::cout << std::any_cast<std::string>(result) << std::endl;
            } else {
                std::cout << "Result obtained (non-string type)" << std::endl;
            }
        } catch (const std::bad_any_cast& e) {
            std::cout << "Unable to cast result" << std::endl;
        }

        print_separator();
        std::cout << "Agent Memory Summary:" << std::endl;
        print_separator();

        auto memory = agent->get_memory();
        auto steps = memory->get_steps();
        
        std::cout << "Total steps: " << steps.size() << std::endl;
        
        for (size_t i = 0; i < steps.size(); ++i) {
            std::cout << "\nStep " << (i + 1) << " - Type: " << steps[i]->get_type() << std::endl;
            
            if (steps[i]->get_type() == "ActionStep") {
                auto action_step = std::dynamic_pointer_cast<ActionStep>(steps[i]);
                if (action_step) {
                    std::cout << "  Step Number: " << action_step->step_number << std::endl;
                    std::cout << "  Duration: " << action_step->timing.duration() << "s" << std::endl;
                    std::cout << "  Tool Calls: " << action_step->tool_calls.size() << std::endl;
                    std::cout << "  Is Final Answer: " << (action_step->is_final_answer ? "Yes" : "No") << std::endl;
                }
            } else if (steps[i]->get_type() == "PlanningStep") {
                auto planning_step = std::dynamic_pointer_cast<PlanningStep>(steps[i]);
                if (planning_step) {
                    std::cout << "  Plan: " << planning_step->plan.substr(0, 100) << "..." << std::endl;
                }
            }
        }

        print_separator();
        std::cout << "Full Logs (JSON):" << std::endl;
        print_separator();
        
        auto logs = agent->get_logs();
        std::cout << logs.dump(2) << std::endl;

        print_separator();
        std::cout << "\nExample 2: CodeAgent" << std::endl;
        print_separator();

        auto code_agent = std::make_shared<CodeAgent>(
            model,
            tools,
            "",
            5,
            0,
            true
        );

        std::string code_task = "Write Python code to calculate the factorial of 5.";
        std::cout << "Task: " << code_task << std::endl;
        print_separator();

        auto code_result = code_agent->run(code_task);

        print_separator();
        std::cout << "Code Agent Result: ";
        try {
            if (code_result.type() == typeid(std::string)) {
                std::cout << std::any_cast<std::string>(code_result) << std::endl;
            }
        } catch (const std::bad_any_cast& e) {
            std::cout << "Unable to cast result" << std::endl;
        }

        std::string full_code = code_agent->get_full_code();
        if (!full_code.empty()) {
            print_separator();
            std::cout << "Generated Code:" << std::endl;
            print_separator();
            std::cout << full_code << std::endl;
        }

        print_separator();

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
