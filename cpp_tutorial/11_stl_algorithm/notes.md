# 第 11 章 · STL 算法与 lambda

## 本章目标
- 会用 `<algorithm>` 的常用算法替代手写循环
- 彻底搞懂 lambda 的捕获方式与生命周期
- 知道什么时候该用 `std::function`、什么时候用 `auto`

## 常用算法速查

| 需求 | 算法 |
|---|---|
| 排序 | `sort`（不稳定）、`stable_sort` |
| 部分排序 | `partial_sort`、`nth_element`（求第 k 大，O(n)） |
| 查找 | `find`、`find_if`、`binary_search`（要求已排序） |
| 计数 | `count`、`count_if` |
| 变换 | `transform` |
| 过滤 | `remove_if` + `erase`（erase-remove 惯用法） |
| 聚合 | `accumulate`、`reduce`（可并行） |
| 极值 | `min_element`、`max_element`、`minmax_element` |
| 判断 | `all_of`、`any_of`、`none_of` |
| 去重 | 先 `sort` 再 `unique` + `erase` |

## 核心要点

**1. 算法接收的是"迭代器区间"**，且都是**左闭右开** `[first, last)`。所以 `end()` 指向最后一个元素的下一位。

**2. lambda 的三种捕获**
```cpp
[=]   // 按值捕获所有外部变量（拷贝，默认 const 不能改）
[&]   // 按引用捕获（能改外部，但生命周期风险大）
[x, &y]  // 混合
[y = std::move(obj)]  // 初始化捕获（C++14），能移动对象进闭包
```

**3. lambda 的生命周期陷阱**：按引用捕获局部变量后，如果 lambda 活得比变量久（比如存进容器、传给异步任务），就会悬垂。
```cpp
std::function<void()> f;
{
    int x = 1;
    f = [&x] { std::cout << x; };   // ❌ x 死了，f 还活着
}
f();  // UB
```

**4. `mutable` lambda**：按值捕获的变量默认是 `const`，要改就加 `mutable`（改的是闭包内的副本）。

**5. `std::function` vs `auto`**：`auto` 存 lambda 无开销（编译器知道确切类型），`std::function` 有类型擦除开销（可能堆分配 + 间接调用）。只有需要"统一类型存不同 lambda"时才用 `std::function`。

**6. 泛型 lambda（C++14）**：`[](auto x) { ... }` 相当于一个模板 `operator()`。

**7. 排序比较器必须是严格弱序**：`return a < b;` 正确；`return a <= b;` 会让 `sort` 越界崩溃（相等元素被认为互相小于）。