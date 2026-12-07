# 多文件工程示例（CMake）

## 目录结构
```
02_multifile/
├── shape.h          ← 接口声明（谁都能 include）
├── shape.cpp        ← 实现（只有编译期需要）
├── main.cpp         ← 使用方
├── CMakeLists.txt   ← 构建脚本
└── README.md
```

## 构建与运行
```bash
cmake -S . -B build
cmake --build build -j
./build/shape_demo
```

## 也可以不用 CMake，手动两步编译
```bash
g++ -std=c++20 -Wall -Wextra -c shape.cpp -o shape.o
g++ -std=c++20 -Wall -Wextra -c main.cpp  -o main.o
g++ shape.o main.o -o shape_demo
./shape_demo
```

## 故意做个实验：把 shape.cpp 从命令里去掉会怎样
```bash
g++ -std=c++20 main.cpp -o shape_demo      # 只编 main.cpp
```
会看到一堆 `undefined reference to geo::Circle::area() const` —— 这就是**链接错误**：
声明找到了（头文件里有），定义没找到（shape.cpp 没参与编译）。
分清这个，90% 的构建问题都能自己定位。

## 再加个实验：头文件里放非 inline 函数定义
在 `shape.h` 里写一个 `double helper() { return 1.0; }`（不加 inline），然后重新构建 →
如果被两个 .cpp 都 include 了，链接时会报 `multiple definition of helper()`。
这就是"头文件只放声明"这条铁律的由来。