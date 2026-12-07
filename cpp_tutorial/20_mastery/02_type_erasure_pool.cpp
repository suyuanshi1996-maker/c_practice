// ============================================================
// 02_type_erasure_pool.cpp —— 手写类型擦除 + 对象池
// ============================================================
#include <iostream>
#include <memory>
#include <vector>
#include <string>
#include <functional>
#include <chrono>
#include <cstddef>
#include <new>
#include <utility>

// ============================================================
// 一、类型擦除：把不同的可调用对象装进同一个容器
// ============================================================
class AnyTask {
public:
    // 接受任意可调用对象（构造函数模板）
    template <typename F>
    AnyTask(F&& f) : impl_(std::make_unique<Model<std::decay_t<F>>>(std::forward<F>(f))) {}

    void operator()() { impl_->call(); }

private:
    struct Concept {                         // 接口：只有虚函数，没有数据
        virtual ~Concept() = default;
        virtual void call() = 0;
    };

    template <typename F>
    struct Model : Concept {                 // 模板化的实现，包住真实类型
        F f;
        explicit Model(F&& fn) : f(std::move(fn)) {}
        void call() override { f(); }
    };

    std::unique_ptr<Concept> impl_;          // 只依赖接口，类型信息被"擦掉"了
};

// ============================================================
// 二、对象池：预分配 + 空闲链表 + placement new
// ============================================================
class ObjectPool {
public:
    explicit ObjectPool(std::size_t block_size, std::size_t count)
        : block_size_(block_size), count_(count)
    {
        // 一次分配所有槽的内存，按最大对齐
        storage_ = std::make_unique<std::byte[]>(block_size_ * count_);
        // 把每个槽串成空闲链表：用槽自己的内存存 next 下标
        for (std::size_t i = 0; i + 1 < count_; ++i) *next_of(i) = i + 1;
        *next_of(count_ - 1) = kEnd;
        free_head_ = 0;
        free_count_ = count_;
    }

    void* allocate()
    {
        if (free_head_ == kEnd) return nullptr;      // 池子空了
        const std::size_t idx = free_head_;
        free_head_ = *next_of(idx);
        --free_count_;
        return slot(idx);
    }

    void deallocate(void* p)
    {
        if (!p) return;
        const std::size_t idx = index_of(p);
        *next_of(idx) = free_head_;                  // 头插回空闲链表
        free_head_ = idx;
        ++free_count_;
    }

    std::size_t free_count() const { return free_count_; }
    std::size_t capacity() const { return count_; }

private:
    static constexpr std::size_t kEnd = static_cast<std::size_t>(-1);

    void* slot(std::size_t i) const { return storage_.get() + i * block_size_; }
    std::size_t* next_of(std::size_t i) const
    {
        return reinterpret_cast<std::size_t*>(storage_.get() + i * block_size_);
    }
    std::size_t index_of(void* p) const
    {
        auto* b = static_cast<std::byte*>(p);
        return static_cast<std::size_t>(b - storage_.get()) / block_size_;
    }

    std::size_t block_size_;
    std::size_t count_;
    std::unique_ptr<std::byte[]> storage_;
    std::size_t free_head_ = 0;
    std::size_t free_count_ = 0;
};

// ---------- 池化后的对象：用 placement new 构造 ----------
struct Particle {
    double x = 0, y = 0, vx = 0, vy = 0;
    explicit Particle(double px = 0) : x(px) {}
    ~Particle() { /* 池化对象析构只做清理，不还内存 */ }
};

int main()
{
    // ---------- 类型擦除演示 ----------
    std::cout << "=== 类型擦除：容器装不同可调用对象 ===\n";
    std::vector<AnyTask> tasks;
    tasks.emplace_back([]{ std::cout << "  任务1：无参 lambda\n"; });
    int captured = 42;
    tasks.emplace_back([captured]{ std::cout << "  任务2：捕获值 " << captured << "\n"; });
    tasks.emplace_back([]{ static int n = 0; std::cout << "  任务3：带状态的函数，第 " << ++n << " 次\n"; });

    for (auto& t : tasks) t();
    for (auto& t : tasks) t();          // 状态保留

    std::cout << "  说明：vector 只能放同一种类型，AnyTask 通过虚接口把真实类型藏起来\n";

    // ---------- 对象池演示 ----------
    std::cout << "\n=== 对象池 ===\n";
    ObjectPool pool(sizeof(Particle), 64);
    std::cout << "  容量 " << pool.capacity() << "，初始空闲 " << pool.free_count() << "\n";

    std::vector<Particle*> live;
    for (int i = 0; i < 3; ++i) {
        void* raw = pool.allocate();
        Particle* p = new (raw) Particle(i * 1.5);       // placement new：在指定内存上构造
        live.push_back(p);
        std::cout << "  分配第 " << i + 1 << " 个，x=" << p->x
                  << "，剩余空闲 " << pool.free_count() << "\n";
    }

    for (auto* p : live) {
        p->~Particle();                                  // 显式析构
        pool.deallocate(p);
    }
    std::cout << "  全部归还后空闲 = " << pool.free_count() << "\n";

    // ---------- 性能对比：new/delete vs 对象池 ----------
    std::cout << "\n=== 性能对比（10 万次创建销毁）===\n";
    constexpr int kN = 100000;

    auto t0 = std::chrono::steady_clock::now();
    for (int i = 0; i < kN; ++i) {
        Particle* p = new Particle(i);
        delete p;
    }
    auto t1 = std::chrono::steady_clock::now();

    ObjectPool pool2(sizeof(Particle), 1);               // 只留 1 个槽，反复复用
    auto t2 = std::chrono::steady_clock::now();
    for (int i = 0; i < kN; ++i) {
        void* raw = pool2.allocate();
        Particle* p = new (raw) Particle(i);
        p->~Particle();
        pool2.deallocate(p);
    }
    auto t3 = std::chrono::steady_clock::now();

    auto us = [](auto a, auto b) {
        return std::chrono::duration_cast<std::chrono::microseconds>(b - a).count();
    };
    std::cout << "  new/delete : " << us(t0, t1) << " us\n";
    std::cout << "  对象池     : " << us(t2, t3) << " us\n";
    std::cout << "  注意：上面的数字不一定是池化更快 —— glibc 的 tcache 缓存了刚释放的块，\n"
              << "  单线程反复 new/delete 同尺寸对象本来就极快，池化反而多了一层函数调用。\n"
              << "  池化真正赢在这三种场景：\n"
              << "    1) 多线程高并发 new/delete：malloc 有 arena 锁竞争\n"
              << "    2) 需要内存地址固定（GPU/驱动/共享内存）\n"
              << "    3) 需要特定对齐或 NUMA 亲和性\n";

    std::cout << "\n=== 提醒 ===\n"
              << "  类型擦除：灵活但有堆分配和间接调用，热路径慎用\n"
              << "  对象池  ：只适合固定大小、频繁复用的对象；不要拿它管理长期大量对象\n"
              << "  生产环境优先用现成方案：std::pmr::memory_resource、boost::pool\n";
    return 0;
}