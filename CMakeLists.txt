cmake_minimum_required(VERSION 3.30)
project(homework)

set(CMAKE_CXX_STANDARD 20)

add_executable(homework main.cpp
        stack.cpp)
add_executable(test_stack stack_test.cpp stack.cpp)