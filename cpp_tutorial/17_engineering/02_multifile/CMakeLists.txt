cmake_minimum_required(VERSION 3.16)
project(shape_demo CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 打开常用警告：这类警告经常能提前暴露真 bug
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(-Wall -Wextra)
endif()

add_executable(shape_demo main.cpp shape.cpp)

# 让 #include "shape.h" 能找到当前目录的头文件
target_include_directories(shape_demo PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})