cmake_minimum_required(VERSION 3.30)
project(homework)

set(CMAKE_CXX_STANDARD 20)

add_executable(homework main.cpp
        payment.cpp
        card_payment.cpp
        cash_payment.cpp
        crypto_payment.cpp
        order.cpp)
add_executable(test_task tests.cpp payment.cpp card_payment.cpp cash_payment.cpp crypto_payment.cpp order.cpp)