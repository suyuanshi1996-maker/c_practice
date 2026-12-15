// ============================================================
// 02_type_erasure_pool.cpp —— 手写「类型擦除」+「对象池」两个进阶技巧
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
// 一、类型擦除：把各种不同的小工具（可调用对象）装进同一个容器
// ============================================================
class AnyTask {
public:
    // 构造函数模板：可以接收任意「能像函数一样调用」的东西（lambda、函数等）
    template <typename F>
    AnyTask(F&& f) : impl_(std::make_unique<Model<std::decay_t<F>>>(std::forward<F>(f))) {}

    void operator()() { impl_->call(); }   // 像调用函数一样调用它：转交给内部实现

private:
    struct Concept {                         // 统一接口：只有虚函数，不管真实类型是什么
        virtual ~Concept() = default;
        virtual void call() = 0;
    };

    template <typename F>
    struct Model : Concept {                 // 模板化的包装盒：把真实类型 F 藏在自己里面
        F f;   // 真正要调用的那个东西
        explicit Model(F&& fn) : f(std::move(fn)) {}   // 把传进来的东西存起来
        void call() override { f(); }   // 真正执行它
    };

    std::unique_ptr<Concept> impl_;          // 外面只看到统一接口，真实类型被「擦掉」了
};

// ============================================================
// 二、对象池：先一次性买好一大块内存，用的时候切一块，用完还回去反复用
// ============================================================
class ObjectPool {
public:
    explicit ObjectPool(std::size_t block_size, std::size_t count)   // 每块多大、一共多少块
        : block_size_(block_size), count_(count)
    {
        // 一次性分配所有槽的内存（相当于一次买下一整排停车位）
        storage_ = std::make_unique<std::byte[]>(block_size_ * count_);
        // 把每个空槽串成「空闲链表」：直接在槽自己的内存里存下一块的编号
        for (std::size_t i = 0; i + 1 < count_; ++i) *next_of(i) = i + 1;   // 串起相邻槽
        *next_of(count_ - 1) = kEnd;   // 最后一块没有下一块，标记为结尾
        free_head_ = 0;   // 空闲链表头：从第 0 块开始拿
        free_count_ = count_;   // 一开始全部空闲
    }

    void* allocate()   // 拿一块内存（返回地址，此时还没在上面构造对象）
    {
        if (free_head_ == kEnd) return nullptr;      // 池子空了，返回空指针
        const std::size_t idx = free_head_;   // 取出空闲链表的第一块
        free_head_ = *next_of(idx);   // 链表头挪到下一块
        --free_count_;   // 空闲数量减一
        return slot(idx);   // 返回这块内存的地址
    }

    void deallocate(void* p)   // 把一块内存还回池子
    {
        if (!p) return;   // 传空指针就什么都不做
        const std::size_t idx = index_of(p);   // 根据地址算出这是第几块
        *next_of(idx) = free_head_;                  // 把这块插回空闲链表开头
        free_head_ = idx;
        ++free_count_;   // 空闲数量加一
    }

    std::size_t free_count() const { return free_count_; }   // 现在还剩多少块空闲
    std::size_t capacity() const { return count_; }   // 池子总共能放多少块

private:
    static constexpr std::size_t kEnd = static_cast<std::size_t>(-1);   // 「没有下一块」的标记

    void* slot(std::size_t i) const { return storage_.get() + i * block_size_; }   // 第 i 块地址
    std::size_t* next_of(std::size_t i) const   // 第 i 块里「下一块编号」存在哪
    {
        // 直接借用这块内存开头的几个字节来存编号
        return reinterpret_cast<std::size_t*>(storage_.get() + i * block_size_);
    }
    std::size_t index_of(void* p) const   // 根据地址反推是第几块：地址差 ÷ 每块大小
    {
        auto* b = static_cast<std::byte*>(p);
        return static_cast<std::size_t>(b - storage_.get()) / block_size_;
    }

    std::size_t block_size_;   // 每块的大小（字节）
    std::size_t count_;   // 总块数
    std::unique_ptr<std::byte[]> storage_;   // 一大块连续内存
    std::size_t free_head_ = 0;   // 空闲链表第一块的编号
    std::size_t free_count_ = 0;   // 当前空闲块数
};

// ---------- 被池化的对象：内存由池子给，用 placement new 在指定位置造出来 ----------
struct Particle {
    double x = 0, y = 0, vx = 0, vy = 0;   // 位置和速度
    explicit Particle(double px = 0) : x(px) {}
    ~Particle() { /* 池化对象析构只做清理，不还内存 */ }
};

int main()
{
    // ---------- 类型擦除演示 ----------
    std::cout << "=== 类型擦除：容器装不同可调用对象 ===\n";
    std::vector<AnyTask> tasks;   // vector 里每个元素类型都一样：AnyTask
    tasks.emplace_back([]{ std::cout << "  任务1：无参 lambda\n"; });   // 任务1：无参函数
    int captured = 42;
    // 任务2：把外面的 captured 变量「抓」进函数里一起用
    tasks.emplace_back([captured]{ std::cout << "  任务2：捕获值 " << captured << "\n"; });
    // 任务3：带自己的状态（static 变量），多次调用会记住执行了几次
    tasks.emplace_back([]{ static int n = 0; std::cout << "  任务3：带状态的函数，第 " << ++n << " 次\n"; });

    for (auto& t : tasks) t();   // 第 1 轮执行：任务3 打印第 1 次
    for (auto& t : tasks) t();          // 第 2 轮执行：任务3 的状态还在，打印第 2 次

    std::cout << "  说明：vector 只能放同一种类型，AnyTask 通过虚接口把真实类型藏起来\n";

    // ---------- 对象池演示 ----------
    std::cout << "\n=== 对象池 ===\n";
    ObjectPool pool(sizeof(Particle), 64);   // 建一个能放 64 个 Particle 的池子
    std::cout << "  容量 " << pool.capacity() << "，初始空闲 " << pool.free_count() << "\n";

    std::vector<Particle*> live;
    for (int i = 0; i < 3; ++i) {
        void* raw = pool.allocate();   // 从池子要一块原始内存
        Particle* p = new (raw) Particle(i * 1.5);       // placement new：在指定内存上造对象
        live.push_back(p);   // 记下来，等会儿要手动清理
        std::cout << "  分配第 " << i + 1 << " 个，x=" << p->x
                  << "，剩余空闲 " << pool.free_count() << "\n";
    }

    for (auto* p : live) {
        p->~Particle();                                  // 显式析构：池子造的对象不会自动析构
        pool.deallocate(p);   // 把内存还给池子
    }
    std::cout << "  全部归还后空闲 = " << pool.free_count() << "\n";

    // ---------- 性能对比：普通 new/delete vs 对象池 ----------
    std::cout << "\n=== 性能对比（10 万次创建销毁）===\n";
    constexpr int kN = 100000;

    auto t0 = std::chrono::steady_clock::now();   // 开始计时
    for (int i = 0; i < kN; ++i) {
        Particle* p = new Particle(i);   // 普通方式：每次向系统申请新内存
        delete p;   // 用完立刻释放
    }
    auto t1 = std::chrono::steady_clock::now();   // 结束计时

    ObjectPool pool2(sizeof(Particle), 1);               // 只留 1 个槽，反复复用
    auto t2 = std::chrono::steady_clock::now();
    for (int i = 0; i < kN; ++i) {
        void* raw = pool2.allocate();   // 从池子拿同一块内存
        Particle* p = new (raw) Particle(i);   // 在原地址上重新构造对象
        p->~Particle();   // 先析构
        pool2.deallocate(p);   // 再还回池子
    }
    auto t3 = std::chrono::steady_clock::now();

    auto us = [](auto a, auto b) {   // 算两个时间点之间差多少微秒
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
