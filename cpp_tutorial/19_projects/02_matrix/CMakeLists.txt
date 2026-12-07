cmake_minimum_required(VERSION 3.16)
project(matrix_demo CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(-Wall -Wextra)
endif()

add_executable(matrix_demo main.cpp matrix.cpp)
target_include_directories(matrix_demo PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})