#include "headers/multi_step_agent.h"

#include <uuid/uuid.h>

#include <iostream>
#include <regex>
#include <sstream>

std::string generate_uuid() {
    uuid_t uuid;
    uuid_generate(uuid);
    char uuid_str[37];
    uuid_unparse(uuid, uuid_str);
    return std::string(uuid_str);
}

MultiStepAgent::MultiStepAgent(std::shared_ptr<OpenAIModel> model,
                               const std::vector<std::shared_ptr<Tool>>& tools,
                               const std::string& system_prompt, int max_steps,
                               int planning_interval, bool verbose)
    : model(model),
      tools(tools),
      max_steps(max_steps),
      planning_interval(planning_interval),
      verbose(verbose),
      current_step(0) {
    this->system_prompt = system_prompt.empty() ? get_default_system_prompt() : system_prompt;
    memory = std::make_shared<AgentMemory>(this->system_prompt);
}

std::string MultiStepAgent::get_default_system_prompt() const {
    std::stringstream ss;
    ss << "You are a helpful AI assistant that can use tools to accomplish tasks.\n\n";

    if (!tools.empty()) {
        ss << "You have access to the following tools:\n\n";
        ss << format_tools_for_prompt();
        ss << "\n\nTo use a tool, respond with a JSON object containing the tool name and "
              "arguments.\n";
    }

    ss << "\nWhen you have completed the task, respond with 'Final Answer: <your answer>'.";

    return ss.str();
}

std::string MultiStepAgent::format_tools_for_prompt() const {
    std::stringstream ss;
    for (const auto& tool : tools) {
        ss << "- " << tool->get_name() << ": " << tool->get_description() << "\n";
        ss << "  Input schema: " << tool->to_json_schema().dump(2) << "\n\n";
    }
    return ss.str();
}

std::string MultiStepAgent::generate_llm_response(const std::vector<ChatMessage>& messages) {
    std::vector<nlohmann::json> json_messages;
    for (const auto& msg : messages) {
        json_messages.push_back(msg.to_json());
    }

    return model->generate(json_messages);
}

std::string MultiStepAgent::execute_tool_call(const ToolCall& tool_call) {
    for (const auto& tool : tools) {
        if (tool->get_name() == tool_call.name) {
            try {
                std::any result = tool->forward(tool_call.arguments);

                if (result.type() == typeid(std::string)) {
                    return std::any_cast<std::string>(result);
                } else if (result.type() == typeid(int)) {
                    return std::to_string(std::any_cast<int>(result));
                } else if (result.type() == typeid(double)) {
                    return std::to_string(std::any_cast<double>(result));
                } else {
                    return "Tool executed successfully";
                }
            } catch (const std::exception& e) {
                return std::string("Error executing tool: ") + e.what();
            }
        }
    }
    return "Tool not found: " + tool_call.name;
}

bool MultiStepAgent::should_plan() const {
    if (planning_interval <= 0)
        return false;
    return (current_step > 0) && (current_step % planning_interval == 0);
}

std::string MultiStepAgent::generate_plan(const std::string& task) {
    std::vector<ChatMessage> planning_messages = memory->write_memory_to_messages(false);

    ChatMessage planning_prompt(
        MessageRole::USER,
        "Based on the task and progress so far, create a step-by-step plan to complete the task. "
        "Be specific and concise.");
    planning_messages.push_back(planning_prompt);

    return generate_llm_response(planning_messages);
}

void MultiStepAgent::log_step(const std::string& message, int level) {
    if (verbose && level <= 1) {
        std::cout << "[Step " << current_step << "] " << message << std::endl;
    }
}

void MultiStepAgent::log_error(const std::string& message) {
    std::cerr << "[ERROR] " << message << std::endl;
}

void MultiStepAgent::register_step_callback(
    const std::string& step_type,
    std::function<void(std::shared_ptr<MemoryStep>, MultiStepAgent*)> callback) {
    step_callbacks[step_type] = callback;
}

void MultiStepAgent::initialize_task(const std::string& task) {
    auto task_step = std::make_shared<TaskStep>(task);
    memory->add_step(task_step);
    current_step = 0;
    final_answer = std::nullopt;
}

bool MultiStepAgent::is_final_answer(const std::string& llm_output) const {
    std::regex final_answer_regex(R"(Final Answer:\s*(.+))", std::regex::icase);
    return std::regex_search(llm_output, final_answer_regex);
}

std::any MultiStepAgent::extract_final_answer(const std::string& llm_output) const {
    std::regex final_answer_regex(R"(Final Answer:\s*(.+))", std::regex::icase);
    std::smatch match;

    if (std::regex_search(llm_output, match, final_answer_regex)) {
        return match[1].str();
    }

    return llm_output;
}

void MultiStepAgent::execute_callbacks(std::shared_ptr<MemoryStep> step) {
    std::string step_type = step->get_type();

    if (step_callbacks.find(step_type) != step_callbacks.end()) {
        step_callbacks[step_type](step, this);
    }
}

std::any MultiStepAgent::run(const std::string& task, bool reset) {
    if (reset) {
        reset_memory();
    }

    initialize_task(task);
    log_step("Starting task: " + task);

    while (current_step < max_steps && !final_answer.has_value()) {
        current_step++;

        if (should_plan()) {
            log_step("Generating plan...");
            std::string plan = generate_plan(task);

            auto planning_step = std::make_shared<PlanningStep>(plan);
            planning_step->timing.complete();
            memory->add_step(planning_step);

            execute_callbacks(planning_step);
            log_step("Plan: " + plan);
        }

        auto action_step = step();

        if (action_step->is_final_answer) {
            log_step("Task completed!");
            break;
        }
    }

    if (current_step >= max_steps && !final_answer.has_value()) {
        log_error("Maximum steps reached without finding final answer");
        return std::string("Maximum steps reached");
    }

    if (final_answer.has_value()) {
        auto final_step = std::make_shared<FinalAnswerStep>(final_answer.value());
        memory->add_step(final_step);
        execute_callbacks(final_step);
        return final_answer.value();
    }

    return std::string("No final answer found");
}

std::shared_ptr<ActionStep> MultiStepAgent::step() {
    auto action_step = std::make_shared<ActionStep>(current_step);

    try {
        auto messages = memory->write_memory_to_messages(false);
        action_step->model_input_messages = messages;

        log_step("Generating response from LLM...");
        std::string llm_output = generate_llm_response(messages);
        action_step->model_output = llm_output;

        log_step("LLM Output: " + llm_output.substr(0, std::min(size_t(100), llm_output.size())) +
                 "...");

        if (is_final_answer(llm_output)) {
            final_answer = extract_final_answer(llm_output);
            action_step->is_final_answer = true;
            action_step->action_output = final_answer.value();
        } else {
            auto tool_calls = parse_tool_calls(llm_output);
            action_step->tool_calls = tool_calls;

            if (!tool_calls.empty()) {
                log_step("Executing " + std::to_string(tool_calls.size()) + " tool call(s)...");

                std::stringstream observations_ss;
                for (const auto& tool_call : tool_calls) {
                    log_step("Calling tool: " + tool_call.name);
                    std::string result = execute_tool_call(tool_call);
                    observations_ss << "Tool: " << tool_call.name << "\nResult: " << result
                                    << "\n\n";
                }

                action_step->observations = observations_ss.str();
                log_step("Tool execution completed");
            }
        }

    } catch (const std::exception& e) {
        log_error(std::string("Error in step: ") + e.what());
        action_step->error = std::make_shared<AgentError>("StepError", e.what());
    }

    action_step->timing.complete();
    memory->add_step(action_step);
    execute_callbacks(action_step);

    return action_step;
}

void MultiStepAgent::reset_memory() {
    memory->reset();
    current_step = 0;
    final_answer = std::nullopt;
}

std::shared_ptr<AgentMemory> MultiStepAgent::get_memory() const {
    return memory;
}

std::vector<ChatMessage> MultiStepAgent::write_memory_to_messages(bool summary_mode) const {
    return memory->write_memory_to_messages(summary_mode);
}

nlohmann::json MultiStepAgent::get_logs() const {
    return memory->get_full_steps();
}

std::string MultiStepAgent::get_full_code() const {
    return memory->return_full_code();
}

std::string ToolCallingAgent::get_default_system_prompt() const {
    std::stringstream ss;
    ss << "You are a helpful AI assistant that uses tools via JSON tool calls.\n\n";

    if (!tools.empty()) {
        ss << "Available tools:\n" << format_tools_for_prompt();
        ss << "\nTo call a tool, respond with a JSON array of tool calls in this format:\n";
        ss << R"([{"name": "tool_name", "arguments": {"arg1": "value1"}}])";
        ss << "\n\n";
    }

    ss << "When done, respond with 'Final Answer: <your answer>'.";
    return ss.str();
}

std::vector<ToolCall> ToolCallingAgent::parse_tool_calls(const std::string& llm_output) {
    std::vector<ToolCall> tool_calls;

    try {
        std::regex json_array_regex(R"(\[[\s\S]*?\])");
        std::smatch match;

        if (std::regex_search(llm_output, match, json_array_regex)) {
            auto json_array = nlohmann::json::parse(match[0].str());

            if (json_array.is_array()) {
                for (const auto& item : json_array) {
                    if (item.contains("name") && item.contains("arguments")) {
                        std::string name = item["name"];
                        nlohmann::json args = item["arguments"];
                        std::string id = generate_uuid();

                        tool_calls.emplace_back(name, args, id);
                    }
                }
            }
        }
    } catch (const std::exception& e) {
        std::cerr << "Error parsing tool calls: " << e.what() << std::endl;
    }

    return tool_calls;
}

CodeAgent::CodeAgent(std::shared_ptr<OpenAIModel> model,
                     const std::vector<std::shared_ptr<Tool>>& tools,
                     const std::string& system_prompt, int max_steps, int planning_interval,
                     bool verbose, const std::vector<std::string>& additional_imports)
    : MultiStepAgent(model, tools, system_prompt, max_steps, planning_interval, verbose),
      additional_authorized_imports(additional_imports) {}

std::string CodeAgent::get_default_system_prompt() const {
    std::stringstream ss;
    ss << "You are a helpful AI assistant that writes Python code to accomplish tasks.\n\n";

    if (!tools.empty()) {
        ss << "You have access to these tools as Python functions:\n";
        ss << format_tools_for_prompt();
        ss << "\n";
    }

    ss << "Write Python code to solve the task. ";
    ss << "Use print() to show results. ";
    ss << "When done, use: final_answer(your_result)\n";

    return ss.str();
}

std::vector<ToolCall> CodeAgent::parse_tool_calls(const std::string& llm_output) {
    std::vector<ToolCall> tool_calls;

    std::regex code_block_regex(R"(```(?:python)?\s*([\s\S]*?)```)");
    std::smatch match;

    if (std::regex_search(llm_output, match, code_block_regex)) {
        std::string code = match[1].str();

        for (const auto& tool : tools) {
            std::string tool_name = tool->get_name();
            std::regex tool_call_regex(tool_name + R"(\s*\(([\s\S]*?)\))");
            std::smatch tool_match;

            if (std::regex_search(code, tool_match, tool_call_regex)) {
                nlohmann::json args;
                try {
                    std::string args_str = tool_match[1].str();
                    args["code_snippet"] = args_str;
                } catch (...) {
                    args = nlohmann::json::object();
                }

                std::string id = generate_uuid();
                tool_calls.emplace_back(tool_name, args, id);
            }
        }

        auto action_step = std::dynamic_pointer_cast<ActionStep>(
            memory->get_steps().empty() ? nullptr : memory->get_steps().back());
        if (action_step) {
            action_step->code_action = code;
        }
    }

    return tool_calls;
}

std::string CodeAgent::execute_code(const std::string& code) {
    return "Code execution not implemented in C++ version. Code: " + code;
}
