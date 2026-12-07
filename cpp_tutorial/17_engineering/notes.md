# 第 17 章 · 工程化

## 本章目标
- 会把一个程序拆成 头文件 + 实现文件 + main
- 会用 CMake 管理多文件工程
- 认识 4 个最常用的设计模式在 C++ 里怎么写

## 一、多文件工程的三条铁律

**铁律 1：头文件只放声明，不放定义**
```cpp
// shape.h
#pragma once                    // 或者 include guard
struct Shape { double area() const; };   // 只声明
```
例外：`inline` 函数、模板、常量（C++17 用 `inline constexpr`）、类内定义的成员函数。

**铁律 2：头文件必须自给自足**
每个头文件被单独 include 时都能编译通过 —— 它用到的所有东西自己 include（`<string>`、`<vector>`…），不要指望调用方先 include 了什么。

**铁律 3：用 `#pragma once` 或 include guard 防重复包含**
```cpp
#pragma once                          // 简单，所有主流编译器都支持
// 或者
#ifndef SHAPE_H
#define SHAPE_H
...
#endif
```

**`inline` 的真正含义**（C++17 起）：允许多个翻译单元里有同名定义，链接器合并成一份。所以头文件里放函数定义必须加 `inline`；不加就是重复定义链接错误。

## 二、编译与链接到底在做什么

```
g++ -c shape.cpp -o shape.o      # 编译：源码 → 目标文件（机器码 + 未解析符号）
g++ -c main.cpp  -o main.o
g++ main.o shape.o -o app        # 链接：把符号拼起来
```

**常见三个报错，分清就不会迷路**

| 报错阶段 | 典型信息 | 原因 |
|---|---|---|
| 编译 | `'X' was not declared` | 没 include、拼错、作用域不对 |
| 链接 | `undefined reference to X` | 有声明没定义；忘了把 .o/.cpp 加进命令 |
| 链接 | `multiple definition of X` | 头文件里放了非 inline 的定义 |
| 运行 | `Segmentation fault` | 空指针、越界、悬垂 |

## 三、CMake 最小可用模板

```cmake
cmake_minimum_required(VERSION 3.16)
project(shape_demo CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(shape_demo main.cpp shape.cpp)
target_include_directories(shape_demo PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
```

构建三步（**out-of-source build**，产物不污染源码目录）：
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/shape_demo
```

改代码后只需要 `cmake --build build`，CMake 自己判断哪些文件要重编。

## 四、常用设计模式（C++ 视角）

| 模式 | 一句话 | C++ 里的实现要点 |
|---|---|---|
| 单例 | 全局唯一实例 | 函数内 `static` 局部变量（C++11 起线程安全），不用双检锁 |
| 工厂 | 按参数造不同派生类 | 返回 `std::unique_ptr<Base>`，用 `switch/map` 分派 |
| 观察者 | 状态变了通知一堆人 | `vector<weak_ptr<Observer>>` 避免循环引用 |
| RAII | 构造获取、析构释放 | 所有资源管理的基础，比"记得手动释放"可靠 |

**单例的现代写法**，一句话就够：
```cpp
static Config& instance() { static Config c; return c; }
```