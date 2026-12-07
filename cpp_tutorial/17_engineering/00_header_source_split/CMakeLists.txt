cmake_minimum_required(VERSION 3.16)
project(header_split_demo CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 打开常用警告：这类警告经常能提前暴露真 bug
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(-Wall -Wextra)
endif()

# 可执行文件由 main.cpp + exhead.cpp 一起编译链接
add_executable(header_split_demo src/main.cpp src/exhead.cpp)

# 让 #include "exhead.h" 能找到 include/ 目录下的头文件
target_include_directories(header_split_demo PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)