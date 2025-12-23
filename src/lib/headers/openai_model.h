#ifndef OPENAI_MODEL_H
#define OPENAI_MODEL_H

#include <map>
#include <nlohmann/json.hpp>
#include <optional>
#include <string>
#include <variant>
#include <vector>

class OpenAIModel {
private:
    std::string model_id;
    std::string api_key;
    std::string api_base;
    std::optional<std::string> organization;
    std::optional<std::string> project;
    std::map<std::string, std::variant<double, int, std::string>> kwargs;

    // Private helper methods
    std::string make_api_call(const nlohmann::json& payload);
    nlohmann::json prepare_request_payload(const std::vector<nlohmann::json>& messages,
                                           const std::vector<std::string>& stop_sequences);

public:
    OpenAIModel(std::string model_id, std::string api_key = "",
                std::string api_base = "https://api.openai.com/v1",
                std::optional<std::string> organization = std::nullopt,
                std::optional<std::string> project = std::nullopt,
                std::map<std::string, std::variant<double, int, std::string>> kwargs =
                    std::map<std::string, std::variant<double, int, std::string>>());

    std::string generate(const std::vector<nlohmann::json>& messages,
                         const std::vector<std::string>& stop_sequences = {});

    std::string generate_stream(const std::vector<nlohmann::json>& messages,
                                std::function<void(const std::string&)> callback,
                                const std::vector<std::string>& stop_sequences = {});

    void set_temperature(double temp);
    void set_max_tokens(int tokens);
    void set_top_p(double top_p);
};

#endif