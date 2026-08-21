cmake_minimum_required(VERSION 4.4.2)

# Project name and language
project(TicTacToe CXX)

# Use C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Turn on helpful warnings (good habit from project #1)
add_compile_options(-Wall -Wextra)

# Define the executable: name "tictactoe", built from src/main.cpp
add_executable(tictactoe src/main.cpp)
