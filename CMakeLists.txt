# 指定构建本项目所需的最低 CMake 版本（低于该版本会直接报错）
cmake_minimum_required(VERSION 3.16)

# project = MyProject
# 声明工程名称和启用的语言（CXX = C++），工程名会作为默认的构建目标前缀
project(wahaha LANGUAGES CXX)

# CMAKE_CXX_STANDARD = 17
# 使用c++版本是17  很多嵌入式的版本是11
# ai c++的语法有可能是混着多个版本的
# 这里把标准定在 C++11：很多嵌入式编译器只支持到 11，写代码时要注意别用更新的语法

# 要求编译器启用 C++11 标准（保持 ON 表示"至少 11，不支持则直接报错"）
set(CMAKE_CXX_STANDARD 11) 
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 把hello.cpp编译成一个可执行文件，名称叫main
# 整个工程的cpp文件 
# 自动收集当前目录下所有 *.cpp 源文件（注意：不会进入子目录）
file(GLOB SOURCES "*.cpp")
# 用收集到的源文件生成可执行目标，产物名称叫 main_wahaha
add_executable(main_wahaha ${SOURCES})

# add_executable(main_wahaha hello.cpp hello2.cpp)
# 手动逐个列出源文件的方式；好处是新增/删除文件时 CMake 能自动感知变化