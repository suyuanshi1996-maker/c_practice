# 指定 CMake 最低版本要求为 3.16
cmake_minimum_required(VERSION 3.16)

# 定义项目名称 wahaha，且仅使用 C++ 语言
project(wahaha LANGUAGES CXX)

# 设置 C++ 编译标准为 C++11
set(CMAKE_CXX_STANDARD 11)
# 强制要求编译器必须支持 C++11，无法满足时报错
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 只收集根目录和 src 目录的 .cpp，避免递归进 build/
file(GLOB ROOT_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")
file(GLOB SRC_SOURCES  CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")
# 将根目录与 src 目录的源文件合并为一个源文件列表
set(SOURCES ${ROOT_SOURCES} ${SRC_SOURCES})

# 根据收集到的源文件生成可执行文件 main_wahaha
add_executable(main_wahaha ${SOURCES})

# 为目标 main_wahaha 添加私有头文件搜索目录 include
target_include_directories(main_wahaha PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)