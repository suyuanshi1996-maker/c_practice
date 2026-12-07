// ============================================================
// 02_weak_cycle.cpp —— 循环引用导致的泄漏，以及 weak_ptr 破解法
// ============================================================
#include <iostream>
#include <memory>
#include <string>

// ---------- 反面教材：双向链表都用 shared_ptr ----------
struct BadNode {
    std::string name;
    std::shared_ptr<BadNode> next;
    std::shared_ptr<BadNode> prev;      // ❌ 环在这里形成

    explicit BadNode(std::string n) : name(std::move(n))
    { std::cout << "  + BadNode " << name << "\n"; }
    ~BadNode() { std::cout << "  - BadNode " << name << "\n"; }
};

// ---------- 正确写法：反向指针用 weak_ptr ----------
struct GoodNode {
    std::string name;
    std::shared_ptr<GoodNode> next;
    std::weak_ptr<GoodNode>   prev;     // ✅ 不增加引用计数，打破环

    explicit GoodNode(std::string n) : name(std::move(n))
    { std::cout << "  + GoodNode " << name << "\n"; }
    ~GoodNode() { std::cout << "  - GoodNode " << name << "\n"; }
};

int main()
{
    // ---------- 1. shared_ptr 循环引用 → 泄漏 ----------
    std::cout << "=== 循环引用（会泄漏，析构函数不会执行）===\n";
    {
        auto a = std::make_shared<BadNode>("A");
        auto b = std::make_shared<BadNode>("B");
        a->next = b;
        b->prev = a;                    // A 和 B 互相持有
        std::cout << "  a.use_count = " << a.use_count()
                  << "  b.use_count = " << b.use_count() << "\n";
        std::cout << "  出块时计数都不为 0 → 谁也不会被 delete\n";
    }
    std::cout << "  ↑ 上面没有打印析构，就是泄漏了\n";

    // ---------- 2. weak_ptr 破环 ----------
    std::cout << "\n=== weak_ptr 破环（能正常析构）===\n";
    {
        auto a = std::make_shared<GoodNode>("A");
        auto b = std::make_shared<GoodNode>("B");
        a->next = b;
        b->prev = a;                    // weak_ptr 赋值，计数不变
        std::cout << "  a.use_count = " << a.use_count()
                  << "（只有 a 自己+next 的持有）\n";
        std::cout << "  b.use_count = " << b.use_count() << "\n";
    }
    std::cout << "  ↑ 析构正常打印，环被打破了\n";

    // ---------- 3. weak_ptr 的正确用法：用之前必须 lock ----------
    std::cout << "\n=== weak_ptr 的用法 ===\n";
    auto owner = std::make_shared<int>(123);
    std::weak_ptr<int> observer = owner;

    std::cout << "  expired? " << observer.expired() << "\n";
    if (auto locked = observer.lock()) {           // lock 返回 shared_ptr，成功则延长生命周期
        std::cout << "  lock 成功，值 = " << *locked
                  << "，此时 use_count = " << locked.use_count() << "\n";
    } else {
        std::cout << "  对象已销毁\n";
    }

    owner.reset();                                  // 主动释放
    std::cout << "  owner.reset() 后 expired? " << observer.expired() << "\n";
    if (auto locked = observer.lock())
        std::cout << "  不会到这里\n";
    else
        std::cout << "  lock 失败（返回空 shared_ptr），安全跳过\n";

    // ---------- 4. 典型应用：缓存/观察者模式 ----------
    std::cout << "\n=== 典型应用 ===\n"
              << "  1) 父节点持有子节点 shared_ptr，子节点持有父节点 weak_ptr\n"
              << "  2) 缓存表存 weak_ptr：对象没人用了自动失效，不阻止回收\n"
              << "  3) 观察者列表存 weak_ptr：观察者销毁后自动跳过\n";
    return 0;
}