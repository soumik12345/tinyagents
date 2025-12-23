#include "../src/lib/headers/openai_model.h"

#include <iostream>

void print_separator() {
    std::cout << "\n" << std::string(80, '=') << "\n" << std::endl;
}

int main() {
    try {
        const char* api_key_env = std::getenv("OPENROUTER_API_KEY");
        if (!api_key_env) {
            std::cerr << "Error: OPENROUTER_API_KEY environment variable not set" << std::endl;
            return 1;
        }

        print_separator();
        std::cout << "OpenAIModel Example - Basic Usage" << std::endl;
        print_separator();

        OpenAIModel model("gpt-4o", api_key_env, "https://openrouter.ai/api/v1");

        model.set_temperature(0.7);
        model.set_max_tokens(1000);

        std::cout << "Model Configuration:" << std::endl;
        std::cout << "  Model: gpt-4o" << std::endl;
        std::cout << "  Temperature: 0.7" << std::endl;
        std::cout << "  Max Tokens: 1000" << std::endl;
        std::cout << "  API Base: https://openrouter.ai/api/v1" << std::endl;

        print_separator();
        std::cout << "Example 1: Simple Question" << std::endl;
        print_separator();

        std::vector<nlohmann::json> messages = {
            {{"role", "user"}, {"content", "Hello, how are you?"}}};

        std::cout << "User: Hello, how are you?" << std::endl;
        std::cout << "\nGenerating response..." << std::endl;

        std::string response = model.generate(messages);
        std::cout << "\nAssistant: " << response << std::endl;

        print_separator();
        std::cout << "Example 2: Multi-turn Conversation" << std::endl;
        print_separator();

        std::vector<nlohmann::json> conversation = {
            {{"role", "user"}, {"content", "What is the capital of France?"}},
            {{"role", "assistant"}, {"content", "The capital of France is Paris."}},
            {{"role", "user"}, {"content", "What is its population?"}}};

        std::cout << "User: What is the capital of France?" << std::endl;
        std::cout << "Assistant: The capital of France is Paris." << std::endl;
        std::cout << "User: What is its population?" << std::endl;
        std::cout << "\nGenerating response..." << std::endl;

        std::string response2 = model.generate(conversation);
        std::cout << "\nAssistant: " << response2 << std::endl;

        print_separator();
        std::cout << "Example 3: System Prompt" << std::endl;
        print_separator();

        std::vector<nlohmann::json> system_messages = {
            {{"role", "system"},
             {"content", "You are a helpful assistant that speaks like a pirate."}},
            {{"role", "user"}, {"content", "Tell me about the weather."}}};

        std::cout << "System: You are a helpful assistant that speaks like a pirate." << std::endl;
        std::cout << "User: Tell me about the weather." << std::endl;
        std::cout << "\nGenerating response..." << std::endl;

        std::string response3 = model.generate(system_messages);
        std::cout << "\nAssistant: " << response3 << std::endl;

        print_separator();
        std::cout << "Example 4: Using Stop Sequences" << std::endl;
        print_separator();

        std::vector<nlohmann::json> stop_messages = {
            {{"role", "user"}, {"content", "Count from 1 to 10."}}};

        std::vector<std::string> stop_sequences = {"5", "6"};

        std::cout << "User: Count from 1 to 10." << std::endl;
        std::cout << "Stop sequences: [\"5\", \"6\"]" << std::endl;
        std::cout << "\nGenerating response..." << std::endl;

        std::string response4 = model.generate(stop_messages, stop_sequences);
        std::cout << "\nAssistant: " << response4 << std::endl;
        std::cout << "(Response stopped at stop sequence)" << std::endl;

        print_separator();
        std::cout << "Example 5: Adjusting Temperature" << std::endl;
        print_separator();

        std::vector<nlohmann::json> creative_messages = {
            {{"role", "user"}, {"content", "Write a creative haiku about coding."}}};

        std::cout << "Testing with high temperature (1.5) for more creativity:" << std::endl;
        model.set_temperature(1.5);

        std::cout << "User: Write a creative haiku about coding." << std::endl;
        std::cout << "\nGenerating response..." << std::endl;

        std::string response5 = model.generate(creative_messages);
        std::cout << "\nAssistant: " << response5 << std::endl;

        print_separator();
        std::cout << "All examples completed successfully!" << std::endl;
        print_separator();

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
