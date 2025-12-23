#include <iostream>

#include "lib/headers/openai_model.h"

int main() {
    std::cout << "TinyAgents - C++ Agent Framework" << std::endl;
    std::cout << "==================================" << std::endl;
    std::cout << "\nAvailable examples:" << std::endl;
    std::cout << "  - openai_model_example: OpenAI Model usage examples" << std::endl;
    std::cout << "  - tool_example: Tool system examples" << std::endl;
    std::cout << "  - google_search_example: Google Search tool example" << std::endl;
    std::cout << "  - final_answer_example: Final Answer tool example" << std::endl;
    std::cout << "  - multi_step_agent_example: MultiStepAgent (ReAct) examples" << std::endl;
    std::cout << "\nBuild and run examples:" << std::endl;
    std::cout << "  cd build" << std::endl;
    std::cout << "  make <example_name>" << std::endl;
    std::cout << "  ./<example_name>" << std::endl;
    std::cout << "\nFor more information, see README.md" << std::endl;

    return 0;
}