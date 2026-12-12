cmake_minimum_required(VERSION 3.30)
project(homework)

set(CMAKE_CXX_STANDARD 20)

add_executable(homework main.cpp segment_tree.cpp)
add_executable(test_st segment_tree.cpp st_tests.cpp)