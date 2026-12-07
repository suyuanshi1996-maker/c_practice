// ============================================================
// 02_condition_async.cpp —— 条件变量生产者消费者、future/promise、并行求和
// ============================================================
#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <queue>
#include <future>
#include <vector>
#include <numeric>
#include <chrono>
#include <string>

// ---------- 1. 生产者-消费者队列（最经典的并发模型）----------
template <typename T>
class BlockingQueue {
public:
    explicit BlockingQueue(std::size_t cap) : cap_(cap) {}

    void push(T v)
    {
        std::unique_lock<std::mutex> lk(m_);
        not_full_.wait(lk, [&] { return q_.size() < cap_ || closed_; });   // 满则等
        if (closed_) return;
        q_.push(std::move(v));
        not_empty_.notify_one();
    }

    bool pop(T& out)
    {
        std::unique_lock<std::mutex> lk(m_);
        not_empty_.wait(lk, [&] { return !q_.empty() || closed_; });       // 空则等
        if (q_.empty()) return false;                                       // 已关闭且空
        out = std::move(q_.front());
        q_.pop();
        not_full_.notify_one();
        return true;
    }

    void close()
    {
        std::lock_guard<std::mutex> lk(m_);
        closed_ = true;
        not_empty_.notify_all();
        not_full_.notify_all();
    }

private:
    std::mutex m_;
    std::condition_variable not_empty_, not_full_;
    std::queue<T> q_;
    std::size_t cap_;
    bool closed_ = false;
};

// ---------- 2. promise / future 手动传值 ----------
int compute_heavy(int x)
{
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    return x * x;
}

// ---------- 3. 并行求和 ----------
long parallel_sum(const std::vector<int>& v, unsigned workers)
{
    std::vector<std::future<long>> futures;
    std::size_t chunk = (v.size() + workers - 1) / workers;

    for (unsigned i = 0; i < workers; ++i) {
        std::size_t b = i * chunk;
        std::size_t e = std::min(v.size(), b + chunk);
        if (b >= e) break;
        futures.push_back(std::async(std::launch::async, [&v, b, e] {
            return std::accumulate(v.begin() + b, v.begin() + e, 0L);
        }));
    }

    long total = 0;
    for (auto& f : futures) total += f.get();
    return total;
}

int main()
{
    // ---------- 生产者-消费者 ----------
    std::cout << "=== 阻塞队列 ===\n";
    BlockingQueue<int> q(3);
    std::atomic<int> consumed{0};

    std::thread producer([&] {
        for (int i = 1; i <= 6; ++i) {
            q.push(i * 10);
            std::cout << "  生产 " << i * 10 << "\n";
        }
        q.close();                       // 生产完要关闭，否则消费者永远等
    });

    std::vector<std::thread> consumers;
    for (int c = 0; c < 2; ++c) {
        consumers.emplace_back([&, c] {
            int v;
            while (q.pop(v)) {
                std::cout << "    消费者" << c << " 拿到 " << v << "\n";
                ++consumed;
            }
        });
    }
    producer.join();
    for (auto& t : consumers) t.join();
    std::cout << "  总消费 " << consumed.load() << " 个\n";

    // ---------- future / promise ----------
    std::cout << "\n=== promise / future ===\n";
    std::promise<std::string> prom;
    std::future<std::string> fut = prom.get_future();

    std::thread t([&prom] {
        std::this_thread::sleep_for(std::chrono::milliseconds(30));
        prom.set_value("来自另一个线程的结果");
    });
    std::cout << "  等待中...\n";
    std::cout << "  收到: " << fut.get() << "\n";       // 阻塞直到有值
    t.join();

    // ---------- async 并行求和 ----------
    std::cout << "\n=== async 并行求和 ===\n";
    std::vector<int> data(1000000);
    std::iota(data.begin(), data.end(), 0);

    auto t0 = std::chrono::steady_clock::now();
    long s1 = std::accumulate(data.begin(), data.end(), 0L);
    auto t1 = std::chrono::steady_clock::now();
    long s2 = parallel_sum(data, 4);
    auto t2 = std::chrono::steady_clock::now();

    auto ms = [](auto a, auto b) {
        return std::chrono::duration_cast<std::chrono::milliseconds>(b - a).count();
    };
    std::cout << "  串行结果 " << s1 << "，耗时 " << ms(t0, t1) << " ms\n";
    std::cout << "  并行结果 " << s2 << "，耗时 " << ms(t1, t2) << " ms\n";
    std::cout << "  结果一致? " << (s1 == s2) << "\n";

    // ---------- async 的坑：不指定 launch 策略可能不并行 ----------
    std::cout << "\n=== async 策略的坑 ===\n";
    auto lazy = std::async([] { return 42; });        // 可能是 deferred（延迟到 get 才跑）
    std::cout << "  未指定策略的 future 在 get() 时才可能执行: " << lazy.get() << "\n";
    std::cout << "  要真并行就写 std::async(std::launch::async, ...)\n";

    std::cout << "\n=== 并发编程四条铁律 ===\n"
              << "  1) 共享可变状态要么加锁，要么用原子，要么干脆不共享\n"
              << "  2) 等待条件必须放在 while/wait(pred) 里防虚假唤醒\n"
              << "  3) 锁的顺序全局统一，或用 scoped_lock 一次拿全\n"
              << "  4) 用 -fsanitize=thread 跑一遍，别靠肉眼找竞争\n";
    return 0;
}