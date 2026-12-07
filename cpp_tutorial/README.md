# C++ 从入门到入土 · 完整教学案例集

> 面向：有基础命令行经验、想系统吃透 C++ 的学习者
> 环境：Ubuntu 26.04 / g++ 15.2 / cmake 4.2，标准统一 `-std=c++20`
> 位置：`~/c_practice/cpp_tutorial`

## 交付状态（已在本机 vm131 实测）

```
Ubuntu 26.04.1 LTS / g++ 15.2.0 / cmake 4.2.3
单文件案例：45 个，编译 45 通过、运行 45 正常退出
CMake 工程：shape_demo / matrix_demo / student_manager 三个全部构建成功
```

复现方式：`bash build_all.sh`（编译 + 运行全部），或 `bash build_all.sh 12` 只看某章。
## 怎么用

```bash
cd ~/c_practice/cpp_tutorial

# 1. 一次编译并运行全部案例（会把每个程序的输出打出来）
bash build_all.sh

# 2. 只看某个章节（参数按路径匹配）
bash build_all.sh 07
bash build_all.sh 19 -r        # -r = 只编译不运行

# 3. 单独手编一个文件
cd 07_class && g++ -std=c++20 -g -Wall 01_class_basics.cpp -o /tmp/a && /tmp/a

# 4. 用 CMake 编译多文件工程（17 / 19 章）
cd 19_projects/01_student_manager && cmake -S . -B build && cmake --build build && ./build/student_manager
cd 19_projects/02_matrix         && cmake -S . -B build && cmake --build build && ./build/matrix_demo
cd 17_engineering/02_multifile   && cmake -S . -B build && cmake --build build && ./build/shape_demo
```

## VS Code 里怎么调试

`.vscode/` 已经配好 `tasks.json` + `launch.json`：

1. 远程连接打开本目录
2. 打开任意 `.cpp`
3. 按 `F5` → 自动编译到 `.bin/` 并用 gdb 启动
4. 行号左侧点红点打断点

前提：`sudo apt install -y gdb`，VS Code 装 `C/C++` 扩展。详见 `.vscode/README.md`。

## 想跑单个文件？一条命令就够

C++ 是编译型语言，不像 Python 直接 `python x.py` 就能跑：**先编译成可执行文件，再运行**。为了省事，这里给你包了一层：

```bash
./run.sh 01_basics/01_hello.cpp      # 编译 + 运行，一条命令
./run.sh 01_hello.cpp                # 只写文件名也行，自动找
./run.sh 08_inherit/02_virtual.cpp -- 3 5    # -- 后面的参数传给程序
```

不想用脚本，就手写两条命令：

```bash
g++ -std=c++20 -g -Wall 01_basics/01_hello.cpp -o /tmp/hello   # 编译
/tmp/hello                                                      # 运行
```

>`-o` 后面是可执行文件名，编译成功后产物就是这个文件；`.cpp` 是源文件不能直接执行。
>多文件工程（17 章的 multifile、19 章两个项目）必须一起编译，`run.sh` 会提示你该用 cmake。
## 目录地图

| 章 | 主题 | 学完你能做什么 |
|---|---|---|
| 01 | 基础语法 | 写出能跑的 hello、懂变量/const/auto/IO |
| 02 | 流程控制 | if/switch/循环/作用域与生命周期 |
| 03 | 函数 | 值传递 vs 引用传递、重载、递归 |
| 04 | 数组与字符串 | 原生数组、C 字符串、std::string |
| 05 | 指针与引用 | 指针运算、const 修饰、new/delete |
| 06 | 结构体与枚举 | struct/enum class/union/位域 |
| 07 | 类与对象 | 构造析构、拷贝移动、运算符重载、RAII |
| 08 | 继承与多态 | 虚函数、纯虚接口、虚析构 |
| 09 | 模板 | 函数/类模板、特化、可变参数、if constexpr |
| 10 | STL 容器 | vector/list/map/set/unordered 选型 |
| 11 | STL 算法与 lambda | sort/find/transform + 闭包 |
| 12 | 智能指针 | unique/shared/weak、循环引用 |
| 13 | 异常处理 | 抛捕获、自定义异常、RAII 守卫、noexcept |
| 14 | 现代 C++ | auto、结构化绑定、constexpr、optional/variant、移动语义、concepts |
| 15 | 并发 | thread/mutex/条件变量/atomic/future |
| 16 | 流与文件 | fstream、stringstream、格式化 |
| 17 | 工程实践 | 分离编译、命名空间、单例、工厂、观察者 |
| 18 | 陷阱与调试 | 未定义行为、悬垂指针、迭代器失效、内存泄漏 |
| 19 | 综合项目 | 学生管理系统、矩阵库（多文件 + CMake） |
| 20 | 入土篇 | CRTP、SFINAE、类型擦除、编译期计算、对象池 |

## 三条铁律（贯穿全套）

1. **先看代码，再看输出，最后看注释里的「为什么」。** 注释里写的是坑，不是教科书复述。
2. **每个案例都能单独编译运行。** 不要靠 IDE 的自动补全猜语义，自己 `g++` 一遍。
3. **遇到段错误别慌。** 先 `g++ -g` 再 `gdb ./a.out`，或者 `-fsanitize=address` 重跑一遍，见 18 章。

## 术语速查

- **UB（未定义行为）**：标准不规定结果的行为，编译器的任何行为都"合法"。段错误、随机值、看起来正常但明天就炸，都是它。
- **RAII**：资源获取即初始化。用对象的生命周期管理资源（内存、文件、锁），析构时自动释放。
- **值语义 / 引用语义**：值语义=拷贝一份；引用语义=共享同一份数据。
- **左值 / 右值**：能取地址的是左值；临时对象是右值。`std::move` 只是把左值强转成右值引用，本身不搬东西。