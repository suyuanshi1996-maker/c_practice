// ============================================================
// 02_raii_noexcept.cpp —— RAII 保证异常安全、noexcept 的真实影响
// ============================================================
#include <iostream>
#include <stdexcept>
#include <vector>
#include <string>
#include <utility>

// ---------- 1. 反面教材：构造函数里裸 new 再抛异常 → 泄漏 ----------
struct Bad {
    int* data;
    explicit Bad(std::size_t n) : data(new int[n])
    {
        if (n == 0) throw std::invalid_argument("n 不能为 0");   // ❌ data 泄漏
    }
    ~Bad() { delete[] data; }
};

// ---------- 2. 正面写法：用 RAII 成员，异常时自动释放 ----------
struct Good {
    std::vector<int> data;                    // vector 自己管内存
    explicit Good(std::size_t n) : data(n)
    {
        if (n == 0) throw std::invalid_argument("n 不能为 0");   // ✅ data 自动析构
    }
};

// ---------- 3. noexcept 影响 vector 扩容选移动还是拷贝 ----------
struct MoveNoexcept {
    std::string s;
    explicit MoveNoexcept(std::string v) : s(std::move(v)) {}
    MoveNoexcept(const MoveNoexcept& o) : s(o.s) { std::cout << "    [拷贝] "; }
    MoveNoexcept(MoveNoexcept&& o) noexcept : s(std::move(o.s)) { std::cout << "    [移动-noexcept] "; }
};

struct MoveThrowing {
    std::string s;
    explicit MoveThrowing(std::string v) : s(std::move(v)) {}
    MoveThrowing(const MoveThrowing& o) : s(o.s) { std::cout << "    [拷贝] "; }
    MoveThrowing(MoveThrowing&& o) : s(std::move(o.s)) { std::cout << "    [移动-可能抛] "; }
};

// ---------- 4. 函数级 noexcept：承诺不抛，调用方可以省掉 try ----------
int safe_div(int a, int b) noexcept
{
    return b == 0 ? 0 : a / b;                // 内部不抛（返回 0 表示错误）
}

int main()
{
    // ---------- RAII 与异常安全 ----------
    std::cout << "=== 构造抛异常时的资源释放 ===\n";
    try { Bad bad(0); }
    catch (const std::exception& e) { std::cout << "  Bad 抛了: " << e.what() << "（但 int[] 已泄漏）\n"; }

    try { Good good(0); }
    catch (const std::exception& e) { std::cout << "  Good 抛了: " << e.what() << "（vector 已自动释放）\n"; }

    // ---------- noexcept 决定 vector 扩容用移动还是拷贝 ----------
    std::cout << "\n=== noexcept 对 vector 扩容的影响 ===\n";
    {
        std::cout << "  MoveNoexcept（移动构造标了 noexcept）:\n";
        std::vector<MoveNoexcept> v1;
        v1.reserve(1);
        v1.emplace_back("a");
        std::cout << "  扩容到 2：";
        v1.emplace_back("b");
        std::cout << "\n  → 老元素被【移动】\n";
    }
    {
        std::cout << "  MoveThrowing（移动构造没标 noexcept）:\n";
        std::vector<MoveThrowing> v2;
        v2.reserve(1);
        v2.emplace_back("a");
        std::cout << "  扩容到 2：";
        v2.emplace_back("b");
        std::cout << "\n  → 老元素被【拷贝】（安全但更慢）\n";
    }
    std::cout << "  结论：移动构造一定标 noexcept，否则容器会退回拷贝\n";

    // ---------- noexcept 函数 ----------
    std::cout << "\n=== noexcept 函数 ===\n";
    std::cout << "  safe_div(10, 2) = " << safe_div(10, 2) << "\n";
    std::cout << "  safe_div(10, 0) = " << safe_div(10, 0) << "（返回 0 表示错误）\n";

    // ---------- 编译期能查的几个点 ----------
    std::cout << "\n=== 类型特征查询 ===\n";
    std::cout << "  is_nothrow_move_constructible<MoveNoexcept> = "
              << std::is_nothrow_move_constructible_v<MoveNoexcept> << "\n";
    std::cout << "  is_nothrow_move_constructible<MoveThrowing> = "
              << std::is_nothrow_move_constructible_v<MoveThrowing> << "\n";

    std::cout << "\n=== 异常安全等级 ===\n"
              << "  基本保证：不泄漏、对象仍可用\n"
              << "  强保证  ：失败后状态完全不变（copy-and-swap 实现）\n"
              << "  不抛保证：noexcept，绝不失败\n";
    return 0;
}