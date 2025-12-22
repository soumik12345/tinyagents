#include "lib/headers/openai_model.h"
#include <iostream>

int main() {
    try {
        const char* api_key_env = std::getenv("OPENROUTER_API_KEY");
        if (!api_key_env) {
            std::cerr << "Error: OPENROUTER_API_KEY environment variable not set" << std::endl;
            return 1;
        }
        
        OpenAIModel model(
            "gpt-4o",
            api_key_env,
            "https://openrouter.ai/api/v1"
        );
        
        model.set_temperature(0.7);
        model.set_max_tokens(1000);
        
        std::vector<nlohmann::json> messages = {
            {{"role", "user"}, {"content", "Hello, how are you?"}}
        };
        
        std::string response = model.generate(messages);
        std::cout << "Response: " << response << std::endl;
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}