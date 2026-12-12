cmake_minimum_required(VERSION 3.30)
project(homework)

set(CMAKE_CXX_STANDARD 20)

add_executable(homework main.cpp heap.cpp)
add_executable(test_bst heap.cpp heap_tests.cpp)