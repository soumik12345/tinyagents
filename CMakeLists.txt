cmake_minimum_required(VERSION 3.12)
project(tinyagents)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Optional: Enable clang-tidy during build (uncomment to enable)
# find_program(CLANG_TIDY_EXE NAMES "clang-tidy")
# if(CLANG_TIDY_EXE)
#     set(CMAKE_CXX_CLANG_TIDY ${CLANG_TIDY_EXE})
# endif()

file(GLOB source_files "${CMAKE_SOURCE_DIR}/src/lib/*.cpp")
include_directories(${PROJECT_NAME} ${CMAKE_SOURCE_DIR}/src/lib/headers)

# Find required packages
find_package(CURL REQUIRED)
find_package(OpenSSL REQUIRED)

# Find UUID library (required for MultiStepAgent)
if(APPLE)
    # On macOS, uuid is part of the system
    set(UUID_LIBRARIES "")
elseif(UNIX)
    find_package(PkgConfig REQUIRED)
    pkg_check_modules(UUID REQUIRED uuid)
endif()

# Use FetchContent to download nlohmann_json
include(FetchContent)
FetchContent_Declare(
    nlohmann_json
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG v3.11.3
)
FetchContent_MakeAvailable(nlohmann_json)

# Main executable
add_executable(tinyagents ${source_files} src/main.cpp)

# Link libraries to the main executable
target_link_libraries(tinyagents PRIVATE 
    CURL::libcurl 
    OpenSSL::SSL 
    OpenSSL::Crypto
    nlohmann_json::nlohmann_json
)

# Tool example executable
add_executable(tool_example ${source_files} examples/tool_example.cpp)
set_target_properties(tool_example PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/examples")

# Link libraries to the tool example executable
target_link_libraries(tool_example PRIVATE 
    CURL::libcurl 
    OpenSSL::SSL 
    OpenSSL::Crypto
    nlohmann_json::nlohmann_json
)

# Google Search Tool example executable
add_executable(google_search_example ${source_files} examples/google_search_example.cpp)
set_target_properties(google_search_example PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/examples")

# Link libraries to the google search example executable
target_link_libraries(google_search_example PRIVATE 
    CURL::libcurl 
    OpenSSL::SSL 
    OpenSSL::Crypto
    nlohmann_json::nlohmann_json
)

# Final Answer Tool example executable
add_executable(final_answer_example ${source_files} examples/final_answer_example.cpp)
set_target_properties(final_answer_example PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/examples")

# Link libraries to the final answer example executable
target_link_libraries(final_answer_example PRIVATE 
    CURL::libcurl 
    OpenSSL::SSL 
    OpenSSL::Crypto
    nlohmann_json::nlohmann_json
)

# MultiStepAgent example executable
add_executable(multi_step_agent_example ${source_files} examples/multi_step_agent_example.cpp)
set_target_properties(multi_step_agent_example PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/examples")

# Link libraries to the multi step agent example executable
target_link_libraries(multi_step_agent_example PRIVATE 
    CURL::libcurl 
    OpenSSL::SSL 
    OpenSSL::Crypto
    nlohmann_json::nlohmann_json
    ${UUID_LIBRARIES}
)

# OpenAI Model example executable
add_executable(openai_model_example ${source_files} examples/openai_model_example.cpp)
set_target_properties(openai_model_example PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/examples")

# Link libraries to the openai model example executable
target_link_libraries(openai_model_example PRIVATE 
    CURL::libcurl 
    OpenSSL::SSL 
    OpenSSL::Crypto
    nlohmann_json::nlohmann_json
)