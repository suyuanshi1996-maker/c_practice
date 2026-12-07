# 第 10 章 · STL 容器

## 本章目标
- 按"访问模式 + 复杂度"选容器，而不是凭感觉
- 知道每种容器什么时候会让迭代器失效

## 选型速查

| 容器 | 底层 | 随机访问 | 头插 | 尾插 | 查找 | 典型场景 |
|---|---|---|---|---|---|---|
| `vector` | 连续数组 | O(1) | O(n) | 均摊 O(1) | O(n) | **默认首选** |
| `deque` | 分段连续 | O(1) | O(1) | O(1) | O(n) | 双端队列 |
| `list` | 双向链表 | ❌ | O(1) | O(1) | O(n) | 频繁中间插入 + 需要稳定迭代器 |
| `forward_list` | 单向链表 | ❌ | O(1) | — | O(n) | 极致省内存 |
| `map` / `set` | 红黑树 | ❌ | — | — | O(log n) | 需要有序遍历 |
| `unordered_map` / `set` | 哈希表 | ❌ | — | — | 平均 O(1) | 只要查找快 |
| `array` | 定长数组 | O(1) | — | — | O(n) | 编译期已知大小 |
| `stack` / `queue` / `priority_queue` | 容器适配器 | — | — | — | — | 语义清晰的专用结构 |

## 核心要点

**1. `vector` 的三件事**：`size()` 是元素数，`capacity()` 是已分配空间，`reserve(n)` 只改容量不改大小。扩容策略通常是 1.5~2 倍，所以 `push_back` 均摊 O(1)。

**2. `vector<bool>` 是特化版本**，按位存储，`operator[]` 返回代理对象，不能取地址。要位图用 `std::bitset` 或 `vector<char>`。

**3. 迭代器失效（面试高频）**
- `vector`：扩容后**所有**迭代器/指针/引用失效；`erase` 后**被删位置之后**的全部失效。
- `deque`：中间插入删除全部失效。
- `list`/`map`/`set`：只有被删元素失效，其余稳定。

正确删除写法：
```cpp
for (auto it = v.begin(); it != v.end(); )
    if (pred(*it)) it = v.erase(it);   // erase 返回下一个有效迭代器
    else ++it;
```

**4. `map` 的 `operator[]` 会插入默认值**——只想查不改就用 `find` 或 `contains`（C++20）。`at()` 找不到会抛异常。

**5. `emplace_back` vs `push_back`**：`emplace` 直接在容器内存里构造，省一次移动；但遇到 `initializer_list` 重载时可能选错，拿不准就用 `push_back`。

**6. 自定义类型做 `map` 的 key**：需要 `operator<`（或给比较器）；做 `unordered_map` 的 key：需要 `std::hash` 特化和 `operator==`。