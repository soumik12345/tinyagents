#include "headers/google_search_tool.h"
#include <stdexcept>
#include <sstream>
#include <cstdlib>
#include <curl/curl.h>

GoogleSearchTool::GoogleSearchTool(const std::string& provider) : provider(provider) {
    name = "web_search";
    description = "Performs a google web search for your query then returns a string of the top search results.";
    
    inputs = {
        {"query", {
            {"type", "string"},
            {"description", "The search query to perform."}
        }},
        {"filter_year", {
            {"type", "integer"},
            {"description", "Optionally restrict results to a certain year"},
            {"nullable", true},
            {"optional", true}
        }}
    };
    
    output_type = "string";
    
    if (provider == "serpapi") {
        organic_key = "organic_results";
        const char* api_key_env = std::getenv("SERPAPI_API_KEY");
        if (api_key_env == nullptr) {
            throw std::runtime_error("Missing API key. Make sure you have 'SERPAPI_API_KEY' in your env variables.");
        }
        api_key = api_key_env;
    } else {
        organic_key = "organic";
        const char* api_key_env = std::getenv("SERPER_API_KEY");
        if (api_key_env == nullptr) {
            throw std::runtime_error("Missing API key. Make sure you have 'SERPER_API_KEY' in your env variables.");
        }
        api_key = api_key_env;
    }
}

static size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp) {
    ((std::string*)userp)->append((char*)contents, size * nmemb);
    return size * nmemb;
}

std::any GoogleSearchTool::forward(const nlohmann::json& args) {
    if (!args.contains("query")) {
        throw std::invalid_argument("Missing required argument: query");
    }
    
    std::string query = args["query"].get<std::string>();
    int filter_year = -1;
    
    if (args.contains("filter_year") && !args["filter_year"].is_null()) {
        filter_year = args["filter_year"].get<int>();
    }
    
    std::string result = perform_search(query, filter_year);
    return result;
}

std::string GoogleSearchTool::perform_search(const std::string& query, int filter_year) {
    CURL* curl;
    CURLcode res;
    std::string readBuffer;
    
    curl = curl_easy_init();
    if (!curl) {
        throw std::runtime_error("Failed to initialize CURL");
    }
    
    std::string base_url;
    std::string params;
    
    if (provider == "serpapi") {
        base_url = "https://serpapi.com/search.json";
        params = "?q=" + std::string(curl_easy_escape(curl, query.c_str(), query.length())) +
                 "&api_key=" + api_key +
                 "&engine=google" +
                 "&google_domain=google.com";
    } else {
        base_url = "https://google.serper.dev/search";
        params = "?q=" + std::string(curl_easy_escape(curl, query.c_str(), query.length())) +
                 "&api_key=" + api_key;
    }
    
    if (filter_year > 0) {
        std::string year_filter = "cdr:1,cd_min:01/01/" + std::to_string(filter_year) + 
                                  ",cd_max:12/31/" + std::to_string(filter_year);
        params += "&tbs=" + std::string(curl_easy_escape(curl, year_filter.c_str(), year_filter.length()));
    }
    
    std::string full_url = base_url + params;
    
    curl_easy_setopt(curl, CURLOPT_URL, full_url.c_str());
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &readBuffer);
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
    
    res = curl_easy_perform(curl);
    
    long http_code = 0;
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &http_code);
    
    curl_easy_cleanup(curl);
    
    if (res != CURLE_OK) {
        throw std::runtime_error("CURL request failed: " + std::string(curl_easy_strerror(res)));
    }
    
    if (http_code != 200) {
        throw std::runtime_error("HTTP request failed with code: " + std::to_string(http_code) + 
                                 "\nResponse: " + readBuffer);
    }
    
    nlohmann::json results;
    try {
        results = nlohmann::json::parse(readBuffer);
    } catch (const nlohmann::json::parse_error& e) {
        throw std::runtime_error("Failed to parse JSON response: " + std::string(e.what()));
    }
    
    if (!results.contains(organic_key)) {
        if (filter_year > 0) {
            throw std::runtime_error("No results found for query: '" + query + 
                                     "' with filtering on year=" + std::to_string(filter_year) + 
                                     ". Use a less restrictive query or do not filter on year.");
        } else {
            throw std::runtime_error("No results found for query: '" + query + 
                                     "'. Use a less restrictive query.");
        }
    }
    
    if (results[organic_key].empty()) {
        std::string year_filter_message = filter_year > 0 ? 
            " with filter year=" + std::to_string(filter_year) : "";
        return "No results found for '" + query + "'" + year_filter_message + 
               ". Try with a more general query, or remove the year filter.";
    }
    
    std::vector<std::string> web_snippets;
    
    for (size_t idx = 0; idx < results[organic_key].size(); ++idx) {
        const auto& page = results[organic_key][idx];
        
        std::string date_published = "";
        if (page.contains("date")) {
            date_published = "\nDate published: " + page["date"].get<std::string>();
        }
        
        std::string source = "";
        if (page.contains("source")) {
            source = "\nSource: " + page["source"].get<std::string>();
        }
        
        std::string snippet = "";
        if (page.contains("snippet")) {
            snippet = "\n" + page["snippet"].get<std::string>();
        }
        
        std::string title = page.contains("title") ? page["title"].get<std::string>() : "";
        std::string link = page.contains("link") ? page["link"].get<std::string>() : "";
        
        std::ostringstream oss;
        oss << idx << ". [" << title << "](" << link << ")" 
            << date_published << source << "\n" << snippet;
        
        web_snippets.push_back(oss.str());
    }
    
    std::ostringstream result;
    result << "## Search Results\n";
    for (size_t i = 0; i < web_snippets.size(); ++i) {
        result << web_snippets[i];
        if (i < web_snippets.size() - 1) {
            result << "\n\n";
        }
    }
    
    return result.str();
}
