#ifndef MULTI_STEP_AGENT_H
#define MULTI_STEP_AGENT_H

#include <functional>
#include <map>
#include <memory>
#include <nlohmann/json.hpp>
#include <optional>
#include <string>
#include <vector>

#include "agent_memory.h"
#include "openai_model.h"
#include "tool.h"

class MultiStepAgent {
protected:
    std::shared_ptr<OpenAIModel> model;
    std::vector<std::shared_ptr<Tool>> tools;
    std::shared_ptr<AgentMemory> memory;
    std::string system_prompt;
    int max_steps;
    int planning_interval;
    bool verbose;

    std::map<std::string, std::function<void(std::shared_ptr<MemoryStep>, MultiStepAgent*)>>
        step_callbacks;

    int current_step;
    std::optional<std::any> final_answer;

    virtual std::string get_default_system_prompt() const;
    virtual std::string format_tools_for_prompt() const;

    virtual std::string generate_llm_response(const std::vector<ChatMessage>& messages);

    virtual std::vector<ToolCall> parse_tool_calls(const std::string& llm_output) = 0;

    virtual std::string execute_tool_call(const ToolCall& tool_call);

    virtual bool should_plan() const;
    virtual std::string generate_plan(const std::string& task);

    virtual void log_step(const std::string& message, int level = 1);
    virtual void log_error(const std::string& message);

public:
    MultiStepAgent(std::shared_ptr<OpenAIModel> model,
                   const std::vector<std::shared_ptr<Tool>>& tools = {},
                   const std::string& system_prompt = "", int max_steps = 10,
                   int planning_interval = 0, bool verbose = true);

    virtual ~MultiStepAgent() = default;

    void register_step_callback(
        const std::string& step_type,
        std::function<void(std::shared_ptr<MemoryStep>, MultiStepAgent*)> callback);

    std::any run(const std::string& task, bool reset = true);

    virtual std::shared_ptr<ActionStep> step();

    void reset_memory();

    std::shared_ptr<AgentMemory> get_memory() const;

    std::vector<ChatMessage> write_memory_to_messages(bool summary_mode = false) const;

    nlohmann::json get_logs() const;

    std::string get_full_code() const;

protected:
    virtual void initialize_task(const std::string& task);

    virtual bool is_final_answer(const std::string& llm_output) const;

    virtual std::any extract_final_answer(const std::string& llm_output) const;

    void execute_callbacks(std::shared_ptr<MemoryStep> step);
};

class ToolCallingAgent : public MultiStepAgent {
protected:
    std::vector<ToolCall> parse_tool_calls(const std::string& llm_output) override;

    std::string get_default_system_prompt() const override;

public:
    using MultiStepAgent::MultiStepAgent;
};

class CodeAgent : public MultiStepAgent {
protected:
    std::vector<std::string> additional_authorized_imports;

    std::vector<ToolCall> parse_tool_calls(const std::string& llm_output) override;

    std::string get_default_system_prompt() const override;

    std::string execute_code(const std::string& code);

public:
    CodeAgent(std::shared_ptr<OpenAIModel> model,
              const std::vector<std::shared_ptr<Tool>>& tools = {},
              const std::string& system_prompt = "", int max_steps = 10, int planning_interval = 0,
              bool verbose = true, const std::vector<std::string>& additional_imports = {});
};

#endif
