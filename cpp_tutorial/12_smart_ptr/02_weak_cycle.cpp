// ============================================================
// 02_weak_cycle.cpp —— 两个 shared_ptr 互相指着会内存泄漏，用 weak_ptr 破解
// ============================================================
#include <iostream>   // 输入输出工具箱
#include <memory>     // 智能指针：shared_ptr / weak_ptr / make_shared
#include <string>     // 字符串

// ---------- 反面教材：双向链表前后两个指针都用 shared_ptr ----------
struct BadNode {
    std::string name;
    std::shared_ptr<BadNode> next;
    std::shared_ptr<BadNode> prev;      // ❌ 环在这里形成：A 指 B，B 又指回 A

    explicit BadNode(std::string n) : name(std::move(n))
    { std::cout << "  + BadNode " << name << "\n"; }
    ~BadNode() { std::cout << "  - BadNode " << name << "\n"; }
};

// ---------- 正确写法：往回指的那个用 weak_ptr（只看着，不算主人） ----------
struct GoodNode {
    std::string name;
    std::shared_ptr<GoodNode> next;
    std::weak_ptr<GoodNode>   prev;     // ✅ weak_ptr 不增加引用计数，环就被打破了

    explicit GoodNode(std::string n) : name(std::move(n))
    { std::cout << "  + GoodNode " << name << "\n"; }
    ~GoodNode() { std::cout << "  - GoodNode " << name << "\n"; }
};

int main()
{
    // ---------- 1. shared_ptr 互相引用 → 谁都不肯放手 → 内存泄漏 ----------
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
    // 正常应该打印「- BadNode A/B」，现在没打印，说明对象根本没被销毁
    std::cout << "  ↑ 上面没有打印析构，就是泄漏了\n";

    // ---------- 2. weak_ptr 破环（能正常析构） ----------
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

    // ---------- 3. weak_ptr 的正确用法：用之前必须先 lock ----------
    std::cout << "\n=== weak_ptr 的用法 ===\n";
    auto owner = std::make_shared<int>(123);   // owner 是主人（shared_ptr）
    std::weak_ptr<int> observer = owner;   // observer 只是旁观者，不增加计数

    std::cout << "  expired? " << observer.expired() << "\n";   // expired 问：对象还在吗？0=还在
    if (auto locked = observer.lock()) {   // lock：临时变成 shared_ptr，拿稳了才敢用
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

    // ---------- 4. 典型应用场景 ----------
    std::cout << "\n=== 典型应用 ===\n"
              << "  1) 父节点持有子节点 shared_ptr，子节点持有父节点 weak_ptr\n"
              << "  2) 缓存表存 weak_ptr：对象没人用了自动失效，不阻止回收\n"
              << "  3) 观察者列表存 weak_ptr：观察者销毁后自动跳过\n";
    return 0;
}
