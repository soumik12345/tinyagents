#ifndef GOOGLE_SEARCH_TOOL_H
#define GOOGLE_SEARCH_TOOL_H

#include "tool.h"
#include <string>

class GoogleSearchTool : public Tool {
public:
    GoogleSearchTool(const std::string& provider = "serpapi");
    
    std::any forward(const nlohmann::json& args) override;

private:
    std::string provider;
    std::string organic_key;
    std::string api_key;
    
    std::string perform_search(const std::string& query, int filter_year);
};

#endif // GOOGLE_SEARCH_TOOL_H
