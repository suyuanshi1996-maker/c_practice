cmake_minimum_required(VERSION 3.16)
project(header_split_demo CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 打开常用警告：这类警告经常能提前暴露真 bug
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(-Wall -Wextra)
endif()

# 可执行文件由 主程序.cpp + 示例函数.cpp 一起编译链接
add_executable(header_split_demo 源文件/主程序.cpp 源文件/示例函数.cpp)

# 让 #include "示例函数.h" 能找到 头文件/ 目录下的头文件
target_include_directories(header_split_demo PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/头文件)