#ifndef FINAL_ANSWER_TOOL_H
#define FINAL_ANSWER_TOOL_H

#include "tool.h"
#include <string>

class FinalAnswerTool : public Tool {
public:
    FinalAnswerTool();
    
    std::any forward(const nlohmann::json& args) override;
};

#endif // FINAL_ANSWER_TOOL_H
