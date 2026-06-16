cmake_minimum_required(VERSION 3.22)
project(binary_search_tree)
set(CMAKE_CXX_STANDARD 17)

add_executable(bst_demo
        main.cpp
        binarysearchtree.cpp
        tests.cpp
        test_suite_helper_functions.cpp
)

# This mirrors: -I ./
target_include_directories(bst_demo PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
