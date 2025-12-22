cmake_minimum_required(VERSION 3.12)
project(tinyagents)

set(CMAKE_CXX_STANDARD 23)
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

add_executable(tinyagents ${source_files} src/main.cpp)

# Link libraries to the executable
target_link_libraries(tinyagents PRIVATE 
    CURL::libcurl 
    OpenSSL::SSL 
    OpenSSL::Crypto
    nlohmann_json::nlohmann_json
)