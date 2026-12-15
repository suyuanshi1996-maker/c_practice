// ============================================================
// 02_condition_async.cpp —— 条件变量版生产者消费者、future/promise、并行求和
// ============================================================
#include <iostream>
#include <thread>              // 线程
#include <mutex>               // 互斥锁
#include <condition_variable>  // 条件变量：一个线程睡等，另一个线程叫醒它
#include <queue>               // 队列：先进先出
#include <future>              // future/promise/async：拿「未来的结果」
#include <vector>
#include <numeric>             // std::accumulate 求和
#include <chrono>              // 计时、sleep
#include <string>

// ---------- 1. 生产者-消费者队列（最经典的并发模型）----------
// 最多能放 cap 个东西：满了生产者就等，空了消费者就等，一放一取互相叫醒
template <typename T>
class BlockingQueue {
public:
    explicit BlockingQueue(std::size_t cap) : cap_(cap) {}   // cap 是队列最多能装几个

    void push(T v)
    {
        std::unique_lock<std::mutex> lk(m_);   // 先锁住，独占访问队列
        // 队列满了就睡在这里等，直到有空位或者队列关闭
        not_full_.wait(lk, [&] { return q_.size() < cap_ || closed_; });
        if (closed_) return;   // 队列已关闭，不再放东西
        q_.push(std::move(v));   // 把东西放进队尾（move 省一次拷贝）
        not_empty_.notify_one();   // 叫醒一个正在等东西的消费者
    }

    bool pop(T& out)
    {
        std::unique_lock<std::mutex> lk(m_);
        // 队列空了就睡在这里等，直到有东西或者队列关闭
        not_empty_.wait(lk, [&] { return !q_.empty() || closed_; });
        if (q_.empty()) return false;   // 已关闭而且队列空：告诉调用者没东西了
        out = std::move(q_.front());   // 取出队头
        q_.pop();
        not_full_.notify_one();   // 叫醒一个正在等空位的生产者
        return true;
    }

    void close()
    {
        std::lock_guard<std::mutex> lk(m_);
        closed_ = true;   // 打上「已关闭」标记，之后 push/pop 不会卡死
        not_empty_.notify_all();   // 叫醒所有在等东西的消费者
        not_full_.notify_all();    // 也把等空位的生产者全部叫醒
    }

private:
    std::mutex m_;   // 保护下面这些数据的锁
    std::condition_variable not_empty_, not_full_;   // 「有东西了」「有空位了」两个通知
    std::queue<T> q_;   // 真正装东西的队列
    std::size_t cap_;   // 最多能装几个
    bool closed_ = false;   // 是否已经关闭
};

// ---------- 2. promise / future 手动传值 ----------
// 模拟一个很慢的计算：先睡 50 毫秒，再返回 x 的平方
int compute_heavy(int x)
{
    std::this_thread::sleep_for(std::chrono::milliseconds(50));   // 假装在干重活
    return x * x;   // 返回平方
}

// ---------- 3. 并行求和：把大数组切成几段，每个线程算一段 ----------
long parallel_sum(const std::vector<int>& v, unsigned workers)
{
    std::vector<std::future<long>> futures;   // 装每个线程的「未来结果」
    std::size_t chunk = (v.size() + workers - 1) / workers;   // 每段多长（向上取整）

    for (unsigned i = 0; i < workers; ++i) {
        std::size_t b = i * chunk;                       // 本段起点
        std::size_t e = std::min(v.size(), b + chunk);   // 本段终点（不越过数组末尾）
        if (b >= e) break;   // 数组已经分完了，不用再开线程
        // 开一个后台线程算 [b, e) 这一段，先把「未来结果凭条」存进 futures
        futures.push_back(std::async(std::launch::async, [&v, b, e] {
            return std::accumulate(v.begin() + b, v.begin() + e, 0L);   // 这一段求和
        }));
    }

    long total = 0;
    for (auto& f : futures) total += f.get();   // get() 等线程算完并拿到结果
    return total;
}

int main()
{
    // ---------- 生产者-消费者 ----------
    std::cout << "=== 阻塞队列 ===\n";
    BlockingQueue<int> q(3);        // 容量为 3 的阻塞队列
    std::atomic<int> consumed{0};   // 统计一共消费了多少个

    std::thread producer([&] {   // 生产者线程：往队列里放 6 个数字
        for (int i = 1; i <= 6; ++i) {
            q.push(i * 10);
            std::cout << "  生产 " << i * 10 << "\n";
        }
        q.close();                       // 放完了要关闭队列，否则消费者会一直等下去
    });

    std::vector<std::thread> consumers;
    for (int c = 0; c < 2; ++c) {
        consumers.emplace_back([&, c] {   // 开 2 个消费者线程
            int v;
            while (q.pop(v)) {   // 能拿到就处理；队列关了且空了就退出循环
                std::cout << "    消费者" << c << " 拿到 " << v << "\n";
                ++consumed;
            }
        });
    }
    producer.join();
    for (auto& t : consumers) t.join();   // 等所有线程结束
    std::cout << "  总消费 " << consumed.load() << " 个\n";

    // ---------- future / promise ----------
    std::cout << "\n=== promise / future ===\n";
    std::promise<std::string> prom;   // promise：承诺以后会交出一个值
    std::future<std::string> fut = prom.get_future();   // future：凭它来取这个值

    std::thread t([&prom] {
        std::this_thread::sleep_for(std::chrono::milliseconds(30));   // 模拟干等 30 毫秒
        prom.set_value("来自另一个线程的结果");   // 把结果交出去
    });
    std::cout << "  等待中...\n";
    std::cout << "  收到: " << fut.get() << "\n";       // get() 会卡住，直到对方交出结果
    t.join();

    // ---------- async 并行求和 ----------
    std::cout << "\n=== async 并行求和 ===\n";
    std::vector<int> data(1000000);   // 100 万个整数
    std::iota(data.begin(), data.end(), 0);   // 填成 0, 1, 2, ..., 999999

    auto t0 = std::chrono::steady_clock::now();   // 记时间：开始
    long s1 = std::accumulate(data.begin(), data.end(), 0L);   // 单线程从头加到尾
    auto t1 = std::chrono::steady_clock::now();   // 记时间：单线程结束
    long s2 = parallel_sum(data, 4);   // 用 4 个线程并行算
    auto t2 = std::chrono::steady_clock::now();   // 记时间：并行结束

    // 把两个时间点之差换算成毫秒
    auto ms = [](auto a, auto b) {
        return std::chrono::duration_cast<std::chrono::milliseconds>(b - a).count();
    };
    std::cout << "  串行结果 " << s1 << "，耗时 " << ms(t0, t1) << " ms\n";
    std::cout << "  并行结果 " << s2 << "，耗时 " << ms(t1, t2) << " ms\n";
    std::cout << "  结果一致? " << (s1 == s2) << "\n";

    // ---------- async 的坑：不写 launch 策略，可能根本不在新线程里跑 ----------
    std::cout << "\n=== async 策略的坑 ===\n";
    // 不带 std::launch::async 时，可能拖到第一次 get() 才执行（叫 deferred）
    auto lazy = std::async([] { return 42; });
    std::cout << "  未指定策略的 future 在 get() 时才可能执行: " << lazy.get() << "\n";
    std::cout << "  要真并行就写 std::async(std::launch::async, ...)\n";

    std::cout << "\n=== 并发编程四条铁律 ===\n"
              << "  1) 共享可变状态要么加锁，要么用原子，要么干脆不共享\n"
              << "  2) 等待条件必须放在 while/wait(pred) 里防虚假唤醒\n"
              << "  3) 锁的顺序全局统一，或用 scoped_lock 一次拿全\n"
              << "  4) 用 -fsanitize=thread 跑一遍，别靠肉眼找竞争\n";
    return 0;
}
