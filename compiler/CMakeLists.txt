cmake_minimum_required(VERSION 3.20)
project(QuartzCompiler VERSION 0.1.0 LANGUAGES CXX)

# Use C++20 for "Safe C++" features (std::span, std::format, etc.)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 1. Define your Source Files
set(SOURCES
        src/main.cpp
        src/lexer.cpp
        src/headers/lexer.h
)

# 2. Create the Executable
add_executable(qz ${SOURCES})

# 3. Include Directories (So you can use #include "lexer.hpp")
target_include_directories(qz PRIVATE include)

# 4. Strict Mode (Treat warnings as errors to keep code "Safe")
if(MSVC)
    target_compile_options(qz PRIVATE /W4 /WX)
else()
    target_compile_options(qz PRIVATE -Wall -Wextra -Werror)
endif()