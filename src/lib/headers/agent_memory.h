#ifndef AGENT_MEMORY_H
#define AGENT_MEMORY_H

#include <any>
#include <chrono>
#include <memory>
#include <nlohmann/json.hpp>
#include <string>
#include <variant>
#include <vector>

enum class MessageRole { SYSTEM, USER, ASSISTANT, TOOL_CALL, TOOL_RESPONSE };

struct ChatMessage {
    MessageRole role;
    std::string content;
    nlohmann::json metadata;

    ChatMessage(MessageRole r, const std::string& c)
        : role(r), content(c), metadata(nlohmann::json::object()) {}

    ChatMessage(MessageRole r, const std::string& c, const nlohmann::json& meta)
        : role(r), content(c), metadata(meta) {}

    nlohmann::json to_json() const;
};

struct Timing {
    std::chrono::time_point<std::chrono::system_clock> start_time;
    std::chrono::time_point<std::chrono::system_clock> end_time;
    bool completed;

    Timing() : completed(false) {
        start_time = std::chrono::system_clock::now();
    }

    void complete() {
        end_time = std::chrono::system_clock::now();
        completed = true;
    }

    double duration() const {
        if (!completed)
            return 0.0;
        auto duration =
            std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time);
        return duration.count() / 1000.0;
    }

    nlohmann::json to_json() const;
};

struct TokenUsage {
    int input_tokens;
    int output_tokens;
    int total_tokens;

    TokenUsage(int input = 0, int output = 0)
        : input_tokens(input), output_tokens(output), total_tokens(input + output) {}

    nlohmann::json to_json() const;
};

struct ToolCall {
    std::string name;
    nlohmann::json arguments;
    std::string id;

    ToolCall(const std::string& n, const nlohmann::json& args, const std::string& call_id)
        : name(n), arguments(args), id(call_id) {}

    nlohmann::json to_json() const;
};

struct AgentError {
    std::string error_type;
    std::string message;
    std::string traceback;

    AgentError(const std::string& type, const std::string& msg, const std::string& trace = "")
        : error_type(type), message(msg), traceback(trace) {}

    nlohmann::json to_json() const;
    std::string to_string() const;
};

class MemoryStep {
public:
    virtual ~MemoryStep() = default;
    virtual nlohmann::json to_json() const = 0;
    virtual std::vector<ChatMessage> to_messages(bool summary_mode = false) const = 0;
    virtual std::string get_type() const = 0;
};

class SystemPromptStep : public MemoryStep {
public:
    std::string system_prompt;

    explicit SystemPromptStep(const std::string& prompt) : system_prompt(prompt) {}

    nlohmann::json to_json() const override;
    std::vector<ChatMessage> to_messages(bool summary_mode = false) const override;
    std::string get_type() const override {
        return "SystemPromptStep";
    }
};

class TaskStep : public MemoryStep {
public:
    std::string task;

    explicit TaskStep(const std::string& t) : task(t) {}

    nlohmann::json to_json() const override;
    std::vector<ChatMessage> to_messages(bool summary_mode = false) const override;
    std::string get_type() const override {
        return "TaskStep";
    }
};

class ActionStep : public MemoryStep {
public:
    int step_number;
    Timing timing;
    std::vector<ChatMessage> model_input_messages;
    std::vector<ToolCall> tool_calls;
    std::shared_ptr<AgentError> error;
    std::string model_output;
    std::string code_action;
    std::string observations;
    std::any action_output;
    std::shared_ptr<TokenUsage> token_usage;
    bool is_final_answer;

    explicit ActionStep(int step_num)
        : step_number(step_num), error(nullptr), token_usage(nullptr), is_final_answer(false) {}

    nlohmann::json to_json() const override;
    std::vector<ChatMessage> to_messages(bool summary_mode = false) const override;
    std::string get_type() const override {
        return "ActionStep";
    }
};

class PlanningStep : public MemoryStep {
public:
    std::vector<ChatMessage> model_input_messages;
    std::string plan;
    Timing timing;
    std::shared_ptr<TokenUsage> token_usage;

    explicit PlanningStep(const std::string& p) : plan(p), token_usage(nullptr) {}

    nlohmann::json to_json() const override;
    std::vector<ChatMessage> to_messages(bool summary_mode = false) const override;
    std::string get_type() const override {
        return "PlanningStep";
    }
};

class FinalAnswerStep : public MemoryStep {
public:
    std::any output;

    explicit FinalAnswerStep(const std::any& out) : output(out) {}

    nlohmann::json to_json() const override;
    std::vector<ChatMessage> to_messages(bool summary_mode = false) const override;
    std::string get_type() const override {
        return "FinalAnswerStep";
    }
};

class AgentMemory {
private:
    std::shared_ptr<SystemPromptStep> system_prompt_step;
    std::vector<std::shared_ptr<MemoryStep>> steps;

public:
    explicit AgentMemory(const std::string& system_prompt);

    void reset();
    void add_step(std::shared_ptr<MemoryStep> step);
    std::vector<std::shared_ptr<MemoryStep>> get_steps() const;
    std::shared_ptr<SystemPromptStep> get_system_prompt() const;

    std::vector<ChatMessage> write_memory_to_messages(bool summary_mode = false) const;
    nlohmann::json get_succinct_steps() const;
    nlohmann::json get_full_steps() const;

    std::string return_full_code() const;
};

#endif
