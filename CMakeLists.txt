cmake_minimum_required(VERSION 3.30)
project(homework)

set(CMAKE_CXX_STANDARD 20)

add_executable(homework main.cpp map_s.cpp)
add_executable(test_map map_s.cpp map_test.cpp)