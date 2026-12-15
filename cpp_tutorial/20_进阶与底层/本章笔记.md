# 第 20 章 · 进阶与底层

到这里你已经能写正常业务代码了。这一章是"入土"部分：讲清 C++ 那些"看起来像魔法"的机制，让你以后看框架源码不再发懵。

## 本章目标
- 看懂 CRTP / SFINAE / 类型擦除这些"老手写法"
- 会用编译期计算替代运行时开销
- 实现一个对象池，理解内存分配的真实成本

## 一、CRTP（奇异递归模板模式）

```cpp
template <typename Derived>
struct Base {
    void interface() { static_cast<Derived*>(this)->impl(); }   // 静态多态
};
struct Foo : Base<Foo> { void impl() { /* ... */ } };
```

**为什么用**：虚函数有间接调用开销 + 阻止内联 + 每个对象多一个 vptr。CRTP 把多态解析到编译期，零开销。

**典型用途**：`std::enable_shared_from_this`、各种数值库的表达式模板、mixin 式加功能。

**代价**：编译期膨胀（每个 Derived 一份 Base 代码）；不能运行期切换实现。

## 二、SFINAE 与 `if constexpr`

**SFINAE** = Substitution Failure Is Not An Error。模板替换失败只是"这个重载不参与"，不是编译错误。

老写法（C++11 风格）：
```cpp
template <typename T>
typename std::enable_if<std::is_integral<T>::value, T>::type f(T x);
```

新写法（C++17/20）：
```cpp
template <typename T>
T f(T x) requires std::integral<T>;          // C++20 concepts
template <typename T>
auto f(T x) { if constexpr (std::is_integral_v<T>) {...} }   // 编译期分支
```

**结论**：能用 `concepts` 就别用 `enable_if`，报错可读性天差地别。

## 三、编译期计算

- `constexpr`：能在编译期求值就在编译期求值
- `consteval`（C++20）：**必须**在编译期求值
- `constinit`（C++20）：保证静态初始化，避免"静态初始化顺序"问题
- 模板元编程：`std::integer_sequence`、`if constexpr` 递归、折叠表达式

**实际价值**：把查表、进制转换、字符串哈希这类"每次都要算"的东西挪到编译期，运行时零成本。

## 四、类型擦除

需求：`vector<任意可调用对象>`、`vector<任意形状>`——但容器只能放同一种类型。

**三种实现**
| 方式 | 机制 | 开销 |
|---|---|---|
| 虚函数 + 基类 | 运行期多态 | 一次间接调用 + 堆分配 |
| `std::function` | 类型擦除 + 小对象优化 | 小闭包无堆分配，大闭包有 |
| `std::any` | 完全类型擦除 | 存值 + 类型检查 |

自己实现类型擦除的核心就是三件事：**存指针（指向模板化的实现）+ 存函数指针表（析构/拷贝/调用）+ 小对象优化**。

## 五、对象池

`new` 一次大约 50–200ns（还可能有锁竞争）。高频创建销毁同尺寸小对象时，池化能快一个数量级。

**对象池三要素**
1. 预分配一大块内存（`vector<std::byte>`），切分成固定大小的槽
2. 空闲链表（用槽自身的内存存 next 指针，零额外空间）
3. 构造用 placement new，析构显式调用 `~T()`

**注意**：池化改变了生命周期语义，`delete` 后内存不还给系统；对象池适合"数量可控、频繁复用"，不适合"长期持有大量对象"。

## 六、往下该学什么

1. **标准库实现**：读一遍 libstdc++ 的 `std::vector`、`std::string`（小字符串优化）、`shared_ptr`（控制块布局）
2. **性能工程**：cache line、false sharing、分支预测、`perf`
3. **并发深入**：内存模型、无锁数据结构、`std::atomic` 的内存序
4. **领域库**：Eigen（数值）、Boost.Asio（网络）、fmt（格式化）、spdlog（日志）
5. **工程实践**：CI、sanitizer 全开、clang-tidy 规则集、代码评审清单

**最后一句**：C++ 的复杂度不是目的。写代码时始终问自己——这段抽象真的让代码更简单了吗？如果答案是否，就退回去写朴素版本。