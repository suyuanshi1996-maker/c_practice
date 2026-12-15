// ============================================================
// 01_thread_mutex.cpp —— 创建线程、join、互斥锁、数据竞争演示
// ============================================================
#include <iostream>   // 输入输出
#include <thread>     // 线程：让程序同时做几件事
#include <mutex>      // 互斥锁：同一时间只让一个线程进门
#include <vector>
#include <atomic>     // 原子变量：操作一步完成，不会被打断
#include <chrono>     // 计时、sleep 延时

std::mutex g_mtx;                   // 一把全局锁，用来保护下面的 g_counter
long g_counter = 0;                 // 普通变量：多线程同时 ++ 会互相冲掉，导致丢数
std::atomic<long> g_atomic{0};      // 原子变量：++ 一步完成，不会被打断

// 不加锁：多个线程一起改同一个变量，结果通常会少一些（数据竞争）
void add_unsafe(int times)
{
    for (int i = 0; i < times; ++i) ++g_counter;   // 没有任何保护，很危险
}

// 加锁：每次改之前先拿锁，改完自动放锁；结果一定对，但会慢一点
void add_locked(int times)
{
    for (int i = 0; i < times; ++i) {
        std::lock_guard<std::mutex> lk(g_mtx);   // 拿到锁；这一轮结束自动解锁
        ++g_counter;                             // 这时只有当前线程能改
    }
}

// 用原子变量：不用锁，速度通常最快
void add_atomic(int times)
{
    for (int i = 0; i < times; ++i) ++g_atomic;   // 原子 ++，安全
}

int main()
{
    constexpr int kThreads = 4;     // 开 4 个线程
    constexpr int kTimes = 100000;  // 每个线程加 10 万次

    // ---------- 1. 最简单的线程 ----------
    std::cout << "=== 线程基础 ===\n";
    std::thread t1([] {   // 建一个线程，大括号里是它要执行的代码
        std::cout << "  子线程 id = " << std::this_thread::get_id() << "\n";
    });
    std::cout << "  主线程 id = " << std::this_thread::get_id() << "\n";
    t1.join();                       // 等子线程跑完再继续；线程最后必须 join 或 detach

    std::cout << "  硬件并发数 = " << std::thread::hardware_concurrency() << "\n";

    // ---------- 2. 数据竞争：不加锁会丢更新 ----------
    std::cout << "\n=== 数据竞争 ===\n";
    g_counter = 0;
    {
        std::vector<std::thread> ts;
        // 启动 kThreads 个线程，每个线程都去执行 add_unsafe(kTimes)
        for (int i = 0; i < kThreads; ++i) ts.emplace_back(add_unsafe, kTimes);
        for (auto& t : ts) t.join();   // 等所有线程跑完
    }
    std::cout << "  不加锁: 期望 " << kThreads * kTimes << " 实际 " << g_counter
              << "（丢了 " << (long)kThreads * kTimes - g_counter << "）\n";

    // ---------- 3. 加锁：结果一定正确 ----------
    std::cout << "\n=== 加锁 ===\n";
    g_counter = 0;
    {
        auto start = std::chrono::steady_clock::now();   // 记下开始时间
        std::vector<std::thread> ts;
        // 同样开 kThreads 个线程，这次换用加锁版本 add_locked
        for (int i = 0; i < kThreads; ++i) ts.emplace_back(add_locked, kTimes);
        for (auto& t : ts) t.join();
        // 算一下从开始到现在过了多少毫秒
        auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
                      std::chrono::steady_clock::now() - start).count();
        std::cout << "  加锁: 结果 " << g_counter << " 正确，耗时 " << ms << " ms\n";
    }

    // ---------- 4. 原子变量：正确且通常更快 ----------
    std::cout << "\n=== 原子变量 ===\n";
    g_atomic = 0;
    {
        auto start = std::chrono::steady_clock::now();   // 记下开始时间
        std::vector<std::thread> ts;
        // 再开 4 个线程，用原子版本 add_atomic
        for (int i = 0; i < kThreads; ++i) ts.emplace_back(add_atomic, kTimes);
        for (auto& t : ts) t.join();
        auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
                      std::chrono::steady_clock::now() - start).count();
        std::cout << "  原子: 结果 " << g_atomic.load() << " 正确，耗时 " << ms << " ms\n";
    }

    // ---------- 5. 死锁演示（只说原理，不真跑）----------
    // 死锁：线程 A 拿着 m1 等 m2，线程 B 拿着 m2 等 m1，双方永远卡住
    std::cout << "\n=== 死锁预防 ===\n"
              << "  ❌ 线程A: lock(m1) 然后 lock(m2)；线程B: lock(m2) 然后 lock(m1)\n"
              << "  ✅ 解决1：所有线程按同一顺序加锁（先 m1 再 m2）\n"
              << "  ✅ 解决2：std::scoped_lock lk(m1, m2);  一次原子地拿两个锁\n";

    {
        std::mutex m1, m2;
        std::scoped_lock both(m1, m2);      // 一次同时拿两把锁，内部会避免死锁
        std::cout << "  scoped_lock 同时锁住 m1 和 m2，安全\n";
    }

    // ---------- 6. 线程 RAII：C++20 的 jthread 结束时自动 join ----------
    std::cout << "\n=== jthread（C++20）===\n";
    {
        // jthread 的线程函数可以带一个 std::stop_token（停止信号）
        std::jthread jt([](std::stop_token st) {
            int i = 0;
            while (!st.stop_requested() && i < 3) {   // 没人喊停且没跑满 3 次就继续
                std::cout << "  jthread 第 " << ++i << " 次循环\n";
                std::this_thread::sleep_for(std::chrono::milliseconds(50));   // 睡 50 毫秒
            }
        });
        std::this_thread::sleep_for(std::chrono::milliseconds(120));   // 主线程等 120 毫秒
        jt.request_stop();              // 发信号请求子线程停下
    }   // 离开大括号时 jt 析构，自动 join，不用手动调
    std::cout << "  jthread 已自动 join\n";
    return 0;
}
