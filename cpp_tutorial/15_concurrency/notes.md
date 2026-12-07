# 第 15 章 · 并发编程

## 本章目标
- 会用 `std::thread`、`std::mutex`、`std::condition_variable`、`std::atomic`、`std::async`
- 知道数据竞争长什么样，怎么用工具查
- 理解为什么"加锁就万事大吉"是错的

## 核心要点

**1. 数据竞争 = UB**。两个线程同时访问同一块内存，至少一个是写，且没有同步 → 结果是未定义行为，不只是"读到旧值"。

**2. `std::thread` 必须 join 或 detach**，否则析构时 `std::terminate`。用 RAII 包一层（`jthread`（C++20）析构自动 join）。

**3. 锁的三件套**
```cpp
std::mutex m;
std::lock_guard lk(m);        // 最简单，作用域内加锁
std::unique_lock lk(m);       // 可手动 lock/unlock，配条件变量必须用它
std::scoped_lock lk(m1, m2);  // 一次锁多个，内部避免死锁
```

**4. 死锁四个必要条件**，破解任一条即可。实践中最有效：**固定加锁顺序**，或用 `std::scoped_lock` 一次拿全。

**5. `condition_variable` 的三个必守规则**
- 等待必须放在 `while` 或 `wait(lk, pred)` 里，防止虚假唤醒。
- 修改共享状态时持锁，改完 `notify_one/notify_all`（notify 不需要持锁）。
- 谓词检查用 `wait(lk, [&]{ return ready; })`。

**6. `atomic` 只保证单个变量的原子性**，不保证多个变量的组合操作。`i++` 在 `atomic<int>` 上是原子的（fetch_add），但 `if (x) x--` 不是。

**7. 内存序**：默认 `seq_cst` 最安全；`acquire/release` 用于性能敏感的配对场景；`relaxed` 只保证原子性不保证顺序。**拿不准就用默认值**。

**8. `std::async`**：最简单的"起个任务拿结果"，`future.get()` 会阻塞。注意默认策略可能是延迟执行（`std::launch::deferred`），要并行就显式传 `std::launch::async`。

**9. 线程数不要超过硬件并发数**：`std::thread::hardware_concurrency()`。CPU 密集任务开太多线程只会互相抢核。

**10. 调试工具**：`-fsanitize=thread`（TSan）能抓数据竞争，`-fsanitize=address` 抓越界和泄漏。