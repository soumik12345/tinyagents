cmake_minimum_required(VERSION 3.12)
project(tinyagents)

set(CMAKE_CXX_STANDARD 23)

file(GLOB source_files "${CMAKE_SOURCE_DIR}/src/lib/*.cpp")
include_directories(${PROJECT_NAME} ${CMAKE_SOURCE_DIR}/src/lib/headers)

add_executable(tinyagents ${source_files} src/main.cpp)