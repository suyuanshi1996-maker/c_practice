// ============================================================
// 03_concepts_ranges.cpp —— C++20 concepts 与 ranges
// ============================================================
#include <iostream>
#include <concepts>
#include <ranges>
#include <vector>
#include <string>
#include <algorithm>
#include <span>

// ---------- 1. 标准 concept 直接用 ----------
template <std::integral T>
T add(T a, T b) { return a + b; }        // 只接受整数，传 double 编译期就报错

// ---------- 2. 自定义 concept ----------
template <typename T>
concept Sized = requires(const T& x) {
    { x.size() } -> std::convertible_to<std::size_t>;   // 要求能用 .size() 且返回能转 size_t
};

template <Sized T>
void print_size(const T& c) { std::cout << "    size = " << c.size() << "\n"; }

// ---------- 3. 用 concept 组合约束 ----------
template <typename T>
concept Addable = requires(T a, T b) {
    { a + b } -> std::same_as<T>;        // 相加结果类型必须还是 T
};

template <Addable T>
T twice(T v) { return v + v; }

// ---------- 4. 简写语法：auto 加约束 ----------
void show(std::integral auto x) { std::cout << "    整数 " << x << "\n"; }

int main()
{
    std::cout << "=== concepts 约束函数模板 ===\n";
    std::cout << "  add(1,2) = " << add(1, 2) << "\n";
    // add(1.5, 2.5);   // ❌ 编译期报错：double 不满足 std::integral
    std::cout << "  （add(1.5,2.5) 会在编译期直接被拒绝，报错只有一行）\n";

    std::cout << "\n=== 自定义 concept：Sized ===\n";
    std::vector<int> v{1, 2, 3};
    std::string s = "hello";
    print_size(v);
    print_size(s);
    // print_size(42);   // ❌ int 没有 .size()

    std::cout << "\n=== concept 组合 ===\n";
    std::cout << "  twice(21) = " << twice(21) << "\n";
    std::cout << "  twice(string(\"ab\")) = " << twice(std::string("ab")) << "\n";

    std::cout << "\n=== 简写约束 ===\n";
    show(42);
    // show("x");   // ❌

    // ---------- 5. ranges：管道式写法，惰性求值 ----------
    std::cout << "\n=== ranges 管道 ===\n";
    std::vector<int> nums{1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    auto even_squares = nums
        | std::views::filter([](int x) { return x % 2 == 0; })   // 筛偶数
        | std::views::transform([](int x) { return x * x; });    // 平方

    std::cout << "  偶数平方: ";
    for (int x : even_squares) std::cout << x << " ";
    std::cout << "\n";

    // 只取前 3 个（惰性：超出部分不算）
    auto first3 = nums | std::views::drop(2) | std::views::take(3);
    std::cout << "  跳过 2 个再取 3 个: ";
    for (int x : first3) std::cout << x << " ";
    std::cout << "\n";

    // 反向视图
    std::cout << "  反向: ";
    for (int x : nums | std::views::reverse | std::views::take(5)) std::cout << x << " ";
    std::cout << "\n";

    // ---------- 6. span：不拥有的连续内存视图 ----------
    std::cout << "\n=== span ===\n";
    auto sum_span = [](std::span<const int> data) {
        long total = 0;
        for (int x : data) total += x;
        return total;
    };
    std::vector<int> big{1, 2, 3, 4, 5};
    int raw[] = {10, 20, 30};
    std::cout << "  sum(vector) = " << sum_span(big) << "\n";
    std::cout << "  sum(原生数组) = " << sum_span(raw) << "（零拷贝，数组也接受）\n";

    std::cout << "\n=== 小结 ===\n"
              << "  concepts：把模板的「潜规则」写进签名，错误提前到编译期且可读\n"
              << "  ranges  ：把「对容器的操作」变成可组合的管道\n"
              << "  span    ：统一的「连续内存视图」，替代 (指针, 长度) 双参数\n";
    return 0;
}