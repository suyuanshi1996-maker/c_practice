# 第 13 章 · 异常处理

## 本章目标
- 会用 try/catch/throw，理解栈展开（stack unwinding）
- 会写自定义异常类
- 知道什么时候不该用异常（嵌入式、实时、性能敏感路径）

## 核心要点

**1. 异常 = 跳出正常流程的"错误通道"**。它和返回值不同：可以不处理就一直往上抛，中间每一层的局部对象都会被正确析构（栈展开）。

**2. 按 `const 引用` 捕获**，别按值（会切片、多一次拷贝），也别用裸指针（谁 delete？）。
```cpp
catch (const std::exception& e) { ... }
```

**3. 捕获顺序：派生类在前，基类在后**。`catch(...)` 放最后。

**4. 标准异常体系**（都继承 `std::exception`）
```
std::exception
├── std::logic_error      （程序 bug 类：invalid_argument、out_of_range）
└── std::runtime_error    （运行期环境问题：overflow_error、range_error）
     └── std::system_error（带 errno）
```

**5. 自定义异常的最佳实践**：继承 `std::runtime_error`，只需传消息。

**6. 构造函数抛异常**：已构造完成的成员会被析构，但**构造函数本身没完成的对象**不会调用自己的析构函数。所以构造函数里如果先申请了裸资源再抛异常，会泄漏 → 用 RAII 成员（智能指针）解决。

**7. 析构函数绝不抛异常**：栈展开过程中再抛 → `std::terminate`。C++11 起析构默认 `noexcept`。

**8. `noexcept`**：承诺不抛异常，编译器能省掉栈展开代码；`vector` 扩容时**只对 noexcept 的移动构造做移动**，否则退回拷贝 —— 这就是为什么移动构造一定要标 `noexcept`。

**9. 异常 vs 错误码**：异常适合"罕见的、无法就地处理的"错误；高频路径、嵌入式、游戏引擎常关掉异常用错误码/`std::optional`。