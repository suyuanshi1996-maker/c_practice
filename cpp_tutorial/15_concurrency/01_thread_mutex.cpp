// ============================================================
// 01_thread_mutex.cpp —— 线程创建、join、互斥锁、数据竞争演示
// ============================================================
#include <iostream>
#include <thread>
#include <mutex>
#include <vector>
#include <atomic>
#include <chrono>

std::mutex g_mtx;
long g_counter = 0;                 // 非原子：多线程 ++ 会丢更新
std::atomic<long> g_atomic{0};      // 原子：++ 是原子的

// 不用锁：数据竞争（结果通常小于预期）
void add_unsafe(int times)
{
    for (int i = 0; i < times; ++i) ++g_counter;
}

// 用锁：正确但有开销
void add_locked(int times)
{
    for (int i = 0; i < times; ++i) {
        std::lock_guard<std::mutex> lk(g_mtx);
        ++g_counter;
    }
}

// 用原子：无锁，通常最快
void add_atomic(int times)
{
    for (int i = 0; i < times; ++i) ++g_atomic;
}

int main()
{
    constexpr int kThreads = 4;
    constexpr int kTimes = 100000;

    // ---------- 1. 最简单的线程 ----------
    std::cout << "=== 线程基础 ===\n";
    std::thread t1([] {
        std::cout << "  子线程 id = " << std::this_thread::get_id() << "\n";
    });
    std::cout << "  主线程 id = " << std::this_thread::get_id() << "\n";
    t1.join();                       // 必须 join 或 detach

    std::cout << "  硬件并发数 = " << std::thread::hardware_concurrency() << "\n";

    // ---------- 2. 数据竞争：不加锁会丢更新 ----------
    std::cout << "\n=== 数据竞争 ===\n";
    g_counter = 0;
    {
        std::vector<std::thread> ts;
        for (int i = 0; i < kThreads; ++i) ts.emplace_back(add_unsafe, kTimes);
        for (auto& t : ts) t.join();
    }
    std::cout << "  不加锁: 期望 " << kThreads * kTimes << " 实际 " << g_counter
              << "（丢了 " << (long)kThreads * kTimes - g_counter << "）\n";

    // ---------- 3. 加锁：正确 ----------
    std::cout << "\n=== 加锁 ===\n";
    g_counter = 0;
    {
        auto start = std::chrono::steady_clock::now();
        std::vector<std::thread> ts;
        for (int i = 0; i < kThreads; ++i) ts.emplace_back(add_locked, kTimes);
        for (auto& t : ts) t.join();
        auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
                      std::chrono::steady_clock::now() - start).count();
        std::cout << "  加锁: 结果 " << g_counter << " 正确，耗时 " << ms << " ms\n";
    }

    // ---------- 4. 原子变量：正确且通常更快 ----------
    std::cout << "\n=== 原子变量 ===\n";
    g_atomic = 0;
    {
        auto start = std::chrono::steady_clock::now();
        std::vector<std::thread> ts;
        for (int i = 0; i < kThreads; ++i) ts.emplace_back(add_atomic, kTimes);
        for (auto& t : ts) t.join();
        auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
                      std::chrono::steady_clock::now() - start).count();
        std::cout << "  原子: 结果 " << g_atomic.load() << " 正确，耗时 " << ms << " ms\n";
    }

    // ---------- 5. 死锁演示（只说原理，不真跑）----------
    std::cout << "\n=== 死锁预防 ===\n"
              << "  ❌ 线程A: lock(m1) 然后 lock(m2)；线程B: lock(m2) 然后 lock(m1)\n"
              << "  ✅ 解决1：所有线程按同一顺序加锁（先 m1 再 m2）\n"
              << "  ✅ 解决2：std::scoped_lock lk(m1, m2);  一次原子地拿两个锁\n";

    {
        std::mutex m1, m2;
        std::scoped_lock both(m1, m2);      // 内部用 std::lock 避免死锁
        std::cout << "  scoped_lock 同时锁住 m1 和 m2，安全\n";
    }

    // ---------- 6. 线程 RAII：C++20 jthread 自动 join ----------
    std::cout << "\n=== jthread（C++20）===\n";
    {
        std::jthread jt([](std::stop_token st) {
            int i = 0;
            while (!st.stop_requested() && i < 3) {
                std::cout << "  jthread 第 " << ++i << " 次循环\n";
                std::this_thread::sleep_for(std::chrono::milliseconds(50));
            }
        });
        std::this_thread::sleep_for(std::chrono::milliseconds(120));
        jt.request_stop();              // 请求停止
    }   // 析构自动 join，不用手动
    std::cout << "  jthread 已自动 join\n";
    return 0;
}