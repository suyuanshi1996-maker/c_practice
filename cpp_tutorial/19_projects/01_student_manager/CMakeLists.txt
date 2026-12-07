cmake_minimum_required(VERSION 3.16)
project(student_manager CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(-Wall -Wextra)
endif()

add_executable(student_manager main.cpp student.cpp)
target_include_directories(student_manager PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})