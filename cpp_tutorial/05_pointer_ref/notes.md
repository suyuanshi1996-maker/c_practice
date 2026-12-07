# 第 05 章 · 指针与引用

## 本章目标
- 理解指针就是"存地址的整数"，以及指针算术的真实含义
- 能把 `const` 放在指针的各个位置并说清含义
- 会用 `new/delete`，并且知道为什么现代 C++ 基本不用它们

## 核心要点

**1. `const` 与指针的四种组合**
```cpp
int x = 1;
const int* p1 = &x;        // 指向常量的指针：不能通过 p1 改 x，但 p1 可以改指向
int* const p2 = &x;        // 常量指针：p2 不能改指向，但 *p2 能改
const int* const p3 = &x;  // 两个都不能改
int const* p4 = &x;        // 等价于 p1（const 修饰的是 int）
```
记法：**const 在 `*` 左边 → 指向的数据是常量；在 `*` 右边 → 指针自己是常量**。

**2. 指针算术按元素大小走**
```cpp
int a[3];  int* p = a;
p + 1  // 地址 +4 字节，不是 +1
```

**3. 数组与指针不是一回事**：`sizeof(数组)` 是总字节数，`sizeof(指针)` 是 8。

**4. 引用本质是"自动解引用的常量指针"**：必须初始化、不能改指向、没有空引用（但可以有悬垂引用）。

**5. `new/delete` 的四个坑**
- `new[]` 必须配 `delete[]`，混用是 UB
- `delete` 之后指针不会变 null，要手动置空
- 重复 delete 是 UB
- `new` 失败抛 `std::bad_alloc`（除非用 `nothrow` 版本）

**6. 现代做法**：不用裸 `new/delete`，用 `std::make_unique` / `std::make_shared`（见 12 章）、`std::vector` 代替动态数组。

**7. 空指针用 `nullptr`**，别用 `NULL` 或 `0`——后者在重载决议里会歧义。