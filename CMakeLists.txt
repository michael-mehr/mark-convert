cmake_minimum_required(VERSION 3.20)
project(mark-convert VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_compile_options(-Wall -Wextra -Wpedantic)
add_executable(mark-convert 
    src/main.cpp
    src/parser.cpp
    src/renderer.cpp
    src/debug.cpp
)
target_include_directories(mark-convert PRIVATE include)
