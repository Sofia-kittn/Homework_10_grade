cmake_minimum_required(VERSION 3.30)
project(homework)

set(CMAKE_CXX_STANDARD 20)

add_executable(homework main.cpp code.cpp)
add_executable(test_runner code.cpp list_test.cpp)