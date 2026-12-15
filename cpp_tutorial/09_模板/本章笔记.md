# 第 09 章 · 模板

## 本章目标
- 会写函数模板和类模板，理解"实例化"发生在编译期
- 会做全特化、偏特化
- 理解可变参数模板和 `if constexpr`

## 核心要点

**1. 模板不是代码，是"代码的生成规则"**。`template<typename T> T max(T,T)` 在编译期按用到的类型各生成一份，所以模板代码必须写在头文件里（否则链接不到）。

**2. 两阶段查找**：模板里的名字，一部分在定义时查找（非依赖名），一部分在实例化时查找（依赖名）。这就是为什么模板里调用别的函数经常要 `this->` 或 `Base<T>::`。

**3. 特化**
```cpp
template<typename T> struct TypeName { static const char* get() { return "unknown"; } };
template<> struct TypeName<int> { static const char* get() { return "int"; } };   // 全特化
template<typename T> struct TypeName<T*> { ... };                                // 偏特化（只对指针）
```
函数模板不能偏特化，只能用重载代替。

**4. 可变参数模板**
```cpp
template<typename... Args> void log(Args&&... args);   // 参数包
sizeof...(args)                                        // 包里有几个
```
C++17 起用**折叠表达式** `(args + ...)` 一行展开，不用再写递归。

**5. `if constexpr`（C++17）**：编译期分支，不成立的分支**根本不编译**。这是替代 SFINAE 写类型分派的首选手法。

**6. 模板的代价**：编译变慢、报错信息变长、代码体积变大（每个类型一份）。好处是零运行时开销。

**7. 概念（concepts，C++20）** 见 14 章，它能把"模板参数必须满足什么"写成签名的一部分，报错从 300 行变成 1 行。