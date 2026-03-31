cmake_minimum_required(VERSION 3.10)
project(BacktestingEngine)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Create executable
add_executable(backtest_engine 
    src/main.cpp
)

# Include directories
target_include_directories(backtest_engine PRIVATE src)

# For MSVC compiler
if(MSVC)
    target_compile_options(backtest_engine PRIVATE /W4)
else()
    target_compile_options(backtest_engine PRIVATE -Wall -Wextra)
endif()
