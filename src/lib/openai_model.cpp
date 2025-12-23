#include "headers/openai_model.h"

#include <curl/curl.h>

#include <stdexcept>

OpenAIModel::OpenAIModel(std::string model_id, std::string api_key, std::string api_base,
                         std::optional<std::string> organization,
                         std::optional<std::string> project,
                         std::map<std::string, std::variant<double, int, std::string>> kwargs)
    : model_id(std::move(model_id)),
      api_key(std::move(api_key)),
      api_base(std::move(api_base)),
      organization(std::move(organization)),
      project(std::move(project)),
      kwargs(std::move(kwargs)) {
    if (this->api_key.empty()) {
        throw std::runtime_error("API key is required");
    }
}

static size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp) {
    ((std::string*)userp)->append((char*)contents, size * nmemb);
    return size * nmemb;
}
std::string OpenAIModel::make_api_call(const nlohmann::json& payload) {
    CURL* curl = curl_easy_init();
    std::string response_string;

    if (curl) {
        std::string url = api_base + "/chat/completions";
        std::string payload_str = payload.dump();

        struct curl_slist* headers = nullptr;
        headers = curl_slist_append(headers, "Content-Type: application/json");
        std::string auth_header = "Authorization: Bearer " + api_key;
        headers = curl_slist_append(headers, auth_header.c_str());

        if (organization.has_value()) {
            std::string org_header = "OpenAI-Organization: " + organization.value();
            headers = curl_slist_append(headers, org_header.c_str());
        }

        curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
        curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
        curl_easy_setopt(curl, CURLOPT_POSTFIELDS, payload_str.c_str());
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response_string);

        CURLcode res = curl_easy_perform(curl);

        curl_slist_free_all(headers);
        curl_easy_cleanup(curl);

        if (res != CURLE_OK) {
            throw std::runtime_error("CURL error: " + std::string(curl_easy_strerror(res)));
        }
    }

    return response_string;
}

nlohmann::json OpenAIModel::prepare_request_payload(
    const std::vector<nlohmann::json>& messages, const std::vector<std::string>& stop_sequences) {
    nlohmann::json payload;
    payload["model"] = model_id;
    payload["messages"] = messages;

    // Add optional parameters from kwargs
    for (const auto& [key, value] : kwargs) {
        const std::string& param_key = key;
        std::visit([&payload, &param_key](auto&& arg) { payload[param_key] = arg; }, value);
    }

    // Add stop sequences if provided
    if (!stop_sequences.empty()) {
        payload["stop"] = stop_sequences;
    }

    return payload;
}

std::string OpenAIModel::generate(const std::vector<nlohmann::json>& messages,
                                  const std::vector<std::string>& stop_sequences) {
    nlohmann::json payload = prepare_request_payload(messages, stop_sequences);
    std::string response = make_api_call(payload);

    // Parse response
    nlohmann::json response_json = nlohmann::json::parse(response);

    if (response_json.contains("choices") && !response_json["choices"].empty()) {
        return response_json["choices"][0]["message"]["content"];
    }

    throw std::runtime_error("Invalid response from API");
}

void OpenAIModel::set_temperature(double temp) {
    kwargs["temperature"] = temp;
}
void OpenAIModel::set_max_tokens(int tokens) {
    kwargs["max_tokens"] = tokens;
}
void OpenAIModel::set_top_p(double top_p) {
    kwargs["top_p"] = top_p;
}