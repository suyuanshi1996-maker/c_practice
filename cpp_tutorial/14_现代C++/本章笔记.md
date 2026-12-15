# 第 14 章 · 现代 C++（11/14/17/20）

## 本章目标
- 用现代语法把老代码写短一半
- 理解移动语义和完美转发（这是"入土"的门槛）
- 会用 `optional` / `variant` / `string_view` / `concepts` / `ranges`

## 按版本速查

| 版本 | 关键特性 |
|---|---|
| C++11 | `auto`、范围 for、lambda、`nullptr`、`enum class`、移动语义、`unique_ptr`、`constexpr`、`override/final` |
| C++14 | 泛型 lambda、函数返回值推导、`make_unique`、二进制字面量 |
| C++17 | 结构化绑定、`if constexpr`、`optional`、`variant`、`any`、`string_view`、折叠表达式、`inline` 变量、`[[fallthrough]]` |
| C++20 | concepts、ranges、协程、`std::format`、`span`、三路比较 `<=>`、`contains`、`starts_with`、`erase_if` |

## 核心要点

**1. 移动语义到底解决了什么**：`std::vector<int> b = a;` 要拷 4MB；`std::vector<int> b = std::move(a);` 只是把内部三个指针搬过去，O(1)。`std::move` **本身不移动任何东西**，它只是一个 `static_cast<T&&>`，真正的搬运发生在移动构造/移动赋值里。

**2. 完美转发**：
```cpp
template <typename T> void f(T&& x);        // 转发引用（万能引用）
template <typename... A> void g(A&&... a) { h(std::forward<A>(a)...); }
```
`T&&` 在模板推导里才叫"转发引用"，`std::forward` 保留实参的左/右值属性。

**3. 结构化绑定**：`auto [a, b] = pair;`、`for (const auto& [k, v] : map)`。

**4. `optional<T>`**：表达"可能没有值"，替代 `指针/NULL` 和魔法值。用 `has_value()`、`value_or()`、`*opt`。

**5. `variant<A,B,C>`**：类型安全的 union，用 `std::visit` 分派，编译器强制你处理所有类型。

**6. `concepts`（C++20）**：把模板约束写进签名，报错从几百行变一行。
```cpp
template <std::integral T> T add(T a, T b) { return a + b; }
```

**7. `ranges`（C++20）**：`views::filter | views::transform` 管道式写法，惰性求值。

**8. 别为了"现代"而现代**：`auto` 到处用会失去可读性；`constexpr` 滥用会让编译变慢。判断标准是"是否让意图更清晰、让错误更早暴露"。