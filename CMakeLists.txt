cmake_minimum_required(VERSION 3.30)
project(homework)

set(CMAKE_CXX_STANDARD 20)

add_executable(homework main.cpp BST.cpp)
add_executable(test_bst BST.cpp bst_tests.cpp)