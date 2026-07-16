cmake_minimum_required(VERSION 3.20)
project(mark-convert VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_compile_options(-Wall -Wextra -Wpedantic)

add_library(mark-convert-lib
    src/parser.cpp
    src/renderer.cpp
    src/debug.cpp
)
target_include_directories(mark-convert-lib PUBLIC include)

add_executable(mark-convert src/main.cpp)
target_link_libraries(mark-convert PRIVATE mark-convert-lib)

include(FetchContent)
FetchContent_Declare(Catch2 GIT_REPOSITORY https://github.com/catchorg/Catch2.git GIT_TAG v3.7.0)
FetchContent_MakeAvailable(Catch2)

add_executable(tests
    tests/test_parser.cpp
    tests/test_renderer.cpp
)
target_link_libraries(tests PRIVATE mark-convert-lib Catch2::Catch2WithMain)

include(CTest)
include(Catch)
catch_discover_tests(tests)
