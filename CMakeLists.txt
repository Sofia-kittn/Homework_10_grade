cmake_minimum_required(VERSION 3.30)
project(homework)

set(CMAKE_CXX_STANDARD 20)

add_executable(homework main.cpp
        message.cpp
        user.cpp)
add_executable(test_task message.cpp
        user.cpp task1_test.cpp)