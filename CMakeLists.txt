cmake_minimum_required(VERSION 3.30)
project(homework)

set(CMAKE_CXX_STANDARD 20)

add_executable(homework main.cpp trie.cpp)
add_executable(test_trie trie.cpp trie_test.cpp)