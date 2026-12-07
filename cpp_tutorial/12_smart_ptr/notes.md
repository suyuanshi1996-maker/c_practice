# 第 12 章 · 智能指针

## 本章目标
- 分清 `unique_ptr` / `shared_ptr` / `weak_ptr` 的所有权语义
- 会用 `weak_ptr` 破解循环引用
- 知道 `make_shared` 为什么比 `new` + `shared_ptr` 好

## 三者对比

| 指针 | 所有权 | 拷贝 | 开销 | 用在哪 |
|---|---|---|---|---|
| `unique_ptr` | 独占 | ❌（只能 move） | 零（和裸指针一样大） | **默认首选** |
| `shared_ptr` | 共享（引用计数） | ✅ | 控制块 + 原子计数 | 确实需要多方共享生命周期 |
| `weak_ptr` | 不拥有 | ✅ | 只多一个指针 | 打破循环、观察者、缓存 |

## 核心要点

**1. 默认用 `unique_ptr`**：不需要共享就用它，零开销、语义最清晰。需要共享时再升级成 `shared_ptr`。

**2. `make_unique` / `make_shared` 优于 `new`**
- 异常安全：`f(shared_ptr<T>(new T), g())` 中 `g()` 抛异常会泄漏；`make_shared` 不会。
- `make_shared` 一次分配（对象 + 控制块连续），少一次 malloc，缓存更好。

**3. 循环引用是 `shared_ptr` 的死穴**
```cpp
struct Node {
    std::shared_ptr<Node> next;   // 两个互相指 → 计数永远不为 0 → 泄漏
    std::weak_ptr<Node>   prev;   // 用 weak 打断环
};
```

**4. `shared_ptr` 的引用计数是原子的**，多线程同时拷贝/销毁是安全的；但**指向的对象本身**不是线程安全的。

**5. 不要用同一个裸指针构造两个 `shared_ptr`**：
```cpp
T* raw = new T;
std::shared_ptr<T> a(raw), b(raw);   // ❌ 两个独立控制块 → double free
```

**6. `enable_shared_from_this`**：类内部需要返回自己的 `shared_ptr` 时用 `shared_from_this()`，直接 `shared_ptr<T>(this)` 会 double free。

**7. 自定义删除器**：`unique_ptr<FILE, decltype(&fclose)> fp(fopen(...), &fclose);` 能把任何资源纳入 RAII。