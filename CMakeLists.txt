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

# Link libraries to the tool example executable
target_link_libraries(tool_example PRIVATE 
    CURL::libcurl 
    OpenSSL::SSL 
    OpenSSL::Crypto
    nlohmann_json::nlohmann_json
)

# Google Search Tool example executable
add_executable(google_search_example ${source_files} examples/google_search_example.cpp)

# Link libraries to the google search example executable
target_link_libraries(google_search_example PRIVATE 
    CURL::libcurl 
    OpenSSL::SSL 
    OpenSSL::Crypto
    nlohmann_json::nlohmann_json
)

# Final Answer Tool example executable
add_executable(final_answer_example ${source_files} examples/final_answer_example.cpp)

# Link libraries to the final answer example executable
target_link_libraries(final_answer_example PRIVATE 
    CURL::libcurl 
    OpenSSL::SSL 
    OpenSSL::Crypto
    nlohmann_json::nlohmann_json
)