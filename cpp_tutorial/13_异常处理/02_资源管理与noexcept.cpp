// ============================================================
// 02_资源管理与noexcept.cpp —— 用 RAII 保证异常安全，以及 noexcept 的真实影响
// ============================================================
#include <iostream>   // 输入输出工具箱
#include <stdexcept>  // 标准异常类型
#include <vector>     // 动态数组
#include <string>     // 字符串
#include <utility>    // std::move

// RAII 的大白话：把资源（内存、文件等）交给一个对象保管，对象一死就自动清理，不怕忘
// ---------- 1. 反面教材：构造函数里自己 new，还没挂上管理就抛异常 → 内存泄漏 ----------
struct Bad {
    int* data;
    explicit Bad(std::size_t n) : data(new int[n])   // 先在堆上申请 n 个 int 的空间
    {
        // ❌ 抛了异常，data 没人接管 → 泄漏
        if (n == 0) throw std::invalid_argument("n 不能为 0");
    }
    ~Bad() { delete[] data; }   // 析构里释放；但构造失败时对象没建成，析构不会被调
};

// ---------- 2. 正面写法：资源交给成员对象管（RAII），抛异常时它会自动清理 ----------
struct Good {
    std::vector<int> data;   // vector 自己管内存，不用手动 new/delete
    explicit Good(std::size_t n) : data(n)
    {
        if (n == 0) throw std::invalid_argument("n 不能为 0");   // ✅ 抛异常时 data 会自动销毁
    }
};

// ---------- 3. noexcept：告诉编译器「这个函数保证不抛异常」 ----------
// 这条信息会影响 vector 扩容时选「移动」还是「拷贝」：
// 只有移动构造标了 noexcept，vector 才敢放心地移动元素（移动途中抛异常会很难收拾）
struct MoveNoexcept {
    std::string s;
    explicit MoveNoexcept(std::string v) : s(std::move(v)) {}
    // 拷贝构造
    MoveNoexcept(const MoveNoexcept& o) : s(o.s) { std::cout << "    [拷贝] "; }
    // 移动构造，末尾的 noexcept 表示「保证不抛异常」
    MoveNoexcept(MoveNoexcept&& o) noexcept : s(std::move(o.s)) { std::cout << "    [移动-noexcept] "; }
};

struct MoveThrowing {
    std::string s;
    explicit MoveThrowing(std::string v) : s(std::move(v)) {}
    // 拷贝构造
    MoveThrowing(const MoveThrowing& o) : s(o.s) { std::cout << "    [拷贝] "; }
    // 移动构造，但没写 noexcept（编译器认为它可能抛异常）
    MoveThrowing(MoveThrowing&& o) : s(std::move(o.s)) { std::cout << "    [移动-可能抛] "; }
};

// ---------- 4. 函数级 noexcept：向调用方承诺不抛异常，调用方可以省掉 try ----------
int safe_div(int a, int b) noexcept
{
    return b == 0 ? 0 : a / b;                // 内部不抛（返回 0 表示错误）
}

int main()
{
    // ---------- RAII 与异常安全 ----------
    std::cout << "=== 构造抛异常时的资源释放 ===\n";
    // Bad 先 new 了数组再抛异常，对象没建成 → 析构不会被调 → 那块内存漏掉了
    try { Bad bad(0); }
    catch (const std::exception& e) { std::cout << "  Bad 抛了: " << e.what() << "（但 int[] 已泄漏）\n"; }

    // Good 的 data 是 vector，抛异常时已经建好的成员会自动销毁 → 不会泄漏
    try { Good good(0); }
    catch (const std::exception& e) { std::cout << "  Good 抛了: " << e.what() << "（vector 已自动释放）\n"; }

    // ---------- noexcept 决定 vector 扩容用移动还是拷贝 ----------
    std::cout << "\n=== noexcept 对 vector 扩容的影响 ===\n";
    {
        std::cout << "  MoveNoexcept（移动构造标了 noexcept）:\n";
        std::vector<MoveNoexcept> v1;
        v1.reserve(1);   // 先只留 1 个位置
        v1.emplace_back("a");   // 放第 1 个元素
        std::cout << "  扩容到 2：";
        v1.emplace_back("b");   // 放第 2 个，空间不够扩容，老元素会被移动
        std::cout << "\n  → 老元素被【移动】\n";
    }
    {
        std::cout << "  MoveThrowing（移动构造没标 noexcept）:\n";
        std::vector<MoveThrowing> v2;
        v2.reserve(1);
        v2.emplace_back("a");
        std::cout << "  扩容到 2：";
        v2.emplace_back("b");   // 移动可能抛异常，为了安全退回拷贝老元素
        std::cout << "\n  → 老元素被【拷贝】（安全但更慢）\n";
    }
    std::cout << "  结论：移动构造一定标 noexcept，否则容器会退回拷贝\n";

    // ---------- noexcept 函数 ----------
    std::cout << "\n=== noexcept 函数 ===\n";
    std::cout << "  safe_div(10, 2) = " << safe_div(10, 2) << "\n";
    std::cout << "  safe_div(10, 0) = " << safe_div(10, 0) << "（返回 0 表示错误）\n";

    // ---------- 编译期就能查出来的类型信息 ----------
    std::cout << "\n=== 类型特征查询 ===\n";
    // is_nothrow_move_constructible_v<T>：编译期问编译器「T 的移动构造保证不抛吗」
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
