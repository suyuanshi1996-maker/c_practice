# 第 06 章 · 结构体、枚举、联合体

## 本章目标
- 会用 `struct` 组织数据，理解内存对齐
- 分清 `enum` 和 `enum class`，并坚持用后者
- 知道 `union` 和位域的适用场景（以及为什么少用）

## 核心要点

**1. `struct` vs `class`**：C++ 里两者唯一区别是**默认访问权限**（struct 默认 public，class 默认 private）。习惯上：纯数据用 struct，有不变式和行为的用 class。

**2. 内存对齐**：编译器为了让 CPU 高效访问，会在成员之间插入填充字节。
```cpp
struct A { char c; int i; };        // sizeof = 8（不是 5）
struct B { int i; char c; };        // sizeof = 8
struct C { char c; int i; char d; };// sizeof = 12
```
原则：每个成员按自身大小对齐，结构体总大小是最大成员大小的整数倍。**把大的成员放前面**能省内存。

**3. `enum` 的老问题**：枚举值会泄漏到外层作用域，且能隐式转成 int。
```cpp
enum Color { RED, GREEN };
enum Fruit { APPLE, BANANA };     // ❌ 冲突？不一定，但 RED/APPLE 都在外层
int x = RED;                      // 允许，类型不安全
```

**4. `enum class`（C++11）解决一切**：强类型、作用域限定、不隐式转换。
```cpp
enum class Color { Red, Green };
Color c = Color::Red;
// int i = c;              // ❌ 编译错误，好！
int i = static_cast<int>(c);  // 要转就显式
```

**5. `union`**：所有成员共享同一块内存，同一时刻只有一个有效。现代用途：类型双关（`std::bit_cast` 更好）、协议解析。**读非最后写入的成员是 UB**。

**6. 位域**：`unsigned flags : 3;` 省空间，但布局依赖编译器、不能取地址。只在协议/寄存器映射里用。

**7. `std::variant` 是现代 union 的替代品**（见 14 章），类型安全、能存非平凡类型。