#include "headers/agent_memory.h"

#include <iomanip>
#include <sstream>

nlohmann::json ChatMessage::to_json() const {
    nlohmann::json j;
    std::string role_str;
    switch (role) {
        case MessageRole::SYSTEM:
            role_str = "system";
            break;
        case MessageRole::USER:
            role_str = "user";
            break;
        case MessageRole::ASSISTANT:
            role_str = "assistant";
            break;
        case MessageRole::TOOL_CALL:
            role_str = "tool_call";
            break;
        case MessageRole::TOOL_RESPONSE:
            role_str = "tool_response";
            break;
    }
    j["role"] = role_str;
    j["content"] = content;
    if (!metadata.empty()) {
        j["metadata"] = metadata;
    }
    return j;
}

nlohmann::json Timing::to_json() const {
    nlohmann::json j;
    auto start_ms =
        std::chrono::duration_cast<std::chrono::milliseconds>(start_time.time_since_epoch())
            .count();
    j["start_time"] = start_ms;

    if (completed) {
        auto end_ms =
            std::chrono::duration_cast<std::chrono::milliseconds>(end_time.time_since_epoch())
                .count();
        j["end_time"] = end_ms;
        j["duration"] = duration();
    } else {
        j["end_time"] = nullptr;
        j["duration"] = nullptr;
    }
    return j;
}

nlohmann::json TokenUsage::to_json() const {
    return {{"input_tokens", input_tokens},
            {"output_tokens", output_tokens},
            {"total_tokens", total_tokens}};
}

nlohmann::json ToolCall::to_json() const {
    return {
        {"id", id}, {"type", "function"}, {"function", {{"name", name}, {"arguments", arguments}}}};
}

nlohmann::json AgentError::to_json() const {
    nlohmann::json j;
    j["error_type"] = error_type;
    j["message"] = message;
    if (!traceback.empty()) {
        j["traceback"] = traceback;
    }
    return j;
}

std::string AgentError::to_string() const {
    std::stringstream ss;
    ss << error_type << ": " << message;
    if (!traceback.empty()) {
        ss << "\n" << traceback;
    }
    return ss.str();
}

nlohmann::json SystemPromptStep::to_json() const {
    return {{"type", "SystemPromptStep"}, {"system_prompt", system_prompt}};
}

std::vector<ChatMessage> SystemPromptStep::to_messages(bool summary_mode) const {
    if (summary_mode) {
        return {};
    }
    return {ChatMessage(MessageRole::SYSTEM, system_prompt)};
}

nlohmann::json TaskStep::to_json() const {
    return {{"type", "TaskStep"}, {"task", task}};
}

std::vector<ChatMessage> TaskStep::to_messages(bool summary_mode) const {
    std::string content = "New task:\n" + task;
    return {ChatMessage(MessageRole::USER, content)};
}

nlohmann::json ActionStep::to_json() const {
    nlohmann::json j;
    j["type"] = "ActionStep";
    j["step_number"] = step_number;
    j["timing"] = timing.to_json();

    if (!model_input_messages.empty()) {
        j["model_input_messages"] = nlohmann::json::array();
        for (const auto& msg : model_input_messages) {
            j["model_input_messages"].push_back(msg.to_json());
        }
    }

    if (!tool_calls.empty()) {
        j["tool_calls"] = nlohmann::json::array();
        for (const auto& tc : tool_calls) {
            j["tool_calls"].push_back(tc.to_json());
        }
    }

    if (error) {
        j["error"] = error->to_json();
    }

    if (!model_output.empty()) {
        j["model_output"] = model_output;
    }

    if (!code_action.empty()) {
        j["code_action"] = code_action;
    }

    if (!observations.empty()) {
        j["observations"] = observations;
    }

    if (token_usage) {
        j["token_usage"] = token_usage->to_json();
    }

    j["is_final_answer"] = is_final_answer;

    return j;
}

std::vector<ChatMessage> ActionStep::to_messages(bool summary_mode) const {
    std::vector<ChatMessage> messages;

    if (!model_output.empty() && !summary_mode) {
        messages.push_back(ChatMessage(MessageRole::ASSISTANT, model_output));
    }

    if (!tool_calls.empty()) {
        std::stringstream ss;
        ss << "Calling tools:\n";
        for (const auto& tc : tool_calls) {
            ss << tc.to_json().dump(2) << "\n";
        }
        messages.push_back(ChatMessage(MessageRole::TOOL_CALL, ss.str()));
    }

    if (!observations.empty()) {
        std::string obs_content = "Observation:\n" + observations;
        messages.push_back(ChatMessage(MessageRole::TOOL_RESPONSE, obs_content));
    }

    if (error) {
        std::string error_message =
            "Error:\n" + error->to_string() +
            "\nNow let's retry: take care not to repeat previous errors! "
            "If you have retried several times, try a completely different approach.\n";
        messages.push_back(ChatMessage(MessageRole::TOOL_RESPONSE, error_message));
    }

    return messages;
}

nlohmann::json PlanningStep::to_json() const {
    nlohmann::json j;
    j["type"] = "PlanningStep";
    j["plan"] = plan;
    j["timing"] = timing.to_json();

    if (!model_input_messages.empty()) {
        j["model_input_messages"] = nlohmann::json::array();
        for (const auto& msg : model_input_messages) {
            j["model_input_messages"].push_back(msg.to_json());
        }
    }

    if (token_usage) {
        j["token_usage"] = token_usage->to_json();
    }

    return j;
}

std::vector<ChatMessage> PlanningStep::to_messages(bool summary_mode) const {
    if (summary_mode) {
        return {};
    }
    return {ChatMessage(MessageRole::ASSISTANT, plan),
            ChatMessage(MessageRole::USER, "Now proceed and carry out this plan.")};
}

nlohmann::json FinalAnswerStep::to_json() const {
    nlohmann::json j;
    j["type"] = "FinalAnswerStep";

    try {
        if (output.type() == typeid(std::string)) {
            j["output"] = std::any_cast<std::string>(output);
        } else if (output.type() == typeid(int)) {
            j["output"] = std::any_cast<int>(output);
        } else if (output.type() == typeid(double)) {
            j["output"] = std::any_cast<double>(output);
        } else {
            j["output"] = "Unknown output type";
        }
    } catch (const std::bad_any_cast&) {
        j["output"] = "Error casting output";
    }

    return j;
}

std::vector<ChatMessage> FinalAnswerStep::to_messages(bool summary_mode) const {
    std::string output_str;
    try {
        if (output.type() == typeid(std::string)) {
            output_str = std::any_cast<std::string>(output);
        } else {
            output_str = "Final answer provided";
        }
    } catch (const std::bad_any_cast&) {
        output_str = "Error retrieving final answer";
    }

    return {ChatMessage(MessageRole::ASSISTANT, output_str)};
}

AgentMemory::AgentMemory(const std::string& system_prompt) {
    system_prompt_step = std::make_shared<SystemPromptStep>(system_prompt);
}

void AgentMemory::reset() {
    steps.clear();
}

void AgentMemory::add_step(std::shared_ptr<MemoryStep> step) {
    steps.push_back(step);
}

std::vector<std::shared_ptr<MemoryStep>> AgentMemory::get_steps() const {
    return steps;
}

std::shared_ptr<SystemPromptStep> AgentMemory::get_system_prompt() const {
    return system_prompt_step;
}

std::vector<ChatMessage> AgentMemory::write_memory_to_messages(bool summary_mode) const {
    std::vector<ChatMessage> messages;

    auto system_messages = system_prompt_step->to_messages(summary_mode);
    messages.insert(messages.end(), system_messages.begin(), system_messages.end());

    for (const auto& step : steps) {
        auto step_messages = step->to_messages(summary_mode);
        messages.insert(messages.end(), step_messages.begin(), step_messages.end());
    }

    return messages;
}

nlohmann::json AgentMemory::get_succinct_steps() const {
    nlohmann::json steps_json = nlohmann::json::array();
    for (const auto& step : steps) {
        nlohmann::json step_json = step->to_json();
        step_json.erase("model_input_messages");
        steps_json.push_back(step_json);
    }
    return steps_json;
}

nlohmann::json AgentMemory::get_full_steps() const {
    nlohmann::json steps_json = nlohmann::json::array();
    for (const auto& step : steps) {
        steps_json.push_back(step->to_json());
    }
    return steps_json;
}

std::string AgentMemory::return_full_code() const {
    std::stringstream ss;
    bool first = true;

    for (const auto& step : steps) {
        if (step->get_type() == "ActionStep") {
            auto action_step = std::dynamic_pointer_cast<ActionStep>(step);
            if (action_step && !action_step->code_action.empty()) {
                if (!first)
                    ss << "\n\n";
                ss << action_step->code_action;
                first = false;
            }
        }
    }

    return ss.str();
}
