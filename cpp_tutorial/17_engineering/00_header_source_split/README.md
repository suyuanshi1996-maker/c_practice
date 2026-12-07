# 头文件与源码文件分离（最小可运行示例）

对应笔记：`.h` 是声明（中介/接口），`.cpp` 是实现（生产者），`main` 是消费者。

## 目录结构

```
00_header_source_split/
├── include/
│   └── exhead.h     # 声明 int add(int a, int b);
├── src/
│   ├── exhead.cpp   # 实现 add：return a + b;
│   └── main.cpp      # 消费者：调用 add(2, 3) 并打印
└── CMakeLists.txt
```

## 三个角色

| 角色 | 文件 | 作用 |
|---|---|---|
| 中介/接口 | `include/exhead.h` | 只声明函数签名，对外公布“有 add 可用” |
| 生产者 | `src/exhead.cpp` | 真正实现 add 的逻辑 |
| 消费者 | `src/main.cpp` | `#include` 头文件后直接调用 `add()` |

## 两种 include 写法

- `#include <iostream>`：尖括号 `<>`，系统/标准库头文件。
- `#include "exhead.h"`：双引号 `""`，自己工程里写的头文件。

## 构建与运行

```bash
cd 17_engineering/00_header_source_split
cmake -S . -B build
cmake --build build
./build/header_split_demo
```

预期输出：

```
5
```

## 为什么要拆开

- 声明和实现分离：改内部实现不影响调用方，只要函数签名不变。
- 头文件给别的模块/别人看，源文件留在本工程编译。
- 多文件工程必须这样组织；单文件小 Demo 才把声明、实现、main 写在一个 `.cpp` 里。