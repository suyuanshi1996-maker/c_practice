// ============================================================
// 03_concepts_ranges.cpp —— C++20 concepts 与 ranges
// ============================================================
#include <iostream>     // 输入输出
#include <concepts>     // concepts：给模板参数「立规矩」
#include <ranges>       // ranges：像水管一样把容器操作串起来
#include <vector>
#include <string>
#include <algorithm>
#include <span>         // span：一段连续内存的「只读窗口」

// ---------- 1. 直接用标准库现成的 concept ----------
template <std::integral T>   // 规矩：T 必须是整数类型
T add(T a, T b) { return a + b; }        // 只接受整数，传 double 编译时就报错

// ---------- 2. 自定义 concept：自己定一条规矩 ----------
template <typename T>
concept Sized = requires(const T& x) {
    // 规矩：x 要有 .size()，而且返回值能当 size_t 用
    { x.size() } -> std::convertible_to<std::size_t>;
};

template <Sized T>   // 只有满足 Sized 规矩的类型才能调用
void print_size(const T& c) { std::cout << "    size = " << c.size() << "\n"; }

// ---------- 3. 把几个 concept 拼在一起 ----------
template <typename T>
concept Addable = requires(T a, T b) {
    { a + b } -> std::same_as<T>;        // 规矩：a + b 能算，且结果类型还是 T
};

template <Addable T>
T twice(T v) { return v + v; }

// ---------- 4. 简写语法：auto 加约束 ----------
void show(std::integral auto x) { std::cout << "    整数 " << x << "\n"; }   // 只能传整数

int main()
{
    std::cout << "=== concepts 约束函数模板 ===\n";
    std::cout << "  add(1,2) = " << add(1, 2) << "\n";
    // add(1.5, 2.5);   // ❌ 编译报错：double 不满足 std::integral
    std::cout << "  （add(1.5,2.5) 会在编译期直接被拒绝，报错只有一行）\n";

    std::cout << "\n=== 自定义 concept：Sized ===\n";
    std::vector<int> v{1, 2, 3};
    std::string s = "hello";
    print_size(v);   // vector 有 .size()，满足规矩
    print_size(s);   // string 也有 .size()，满足规矩
    // print_size(42);   // ❌ 编译报错：int 没有 .size()

    std::cout << "\n=== concept 组合 ===\n";
    std::cout << "  twice(21) = " << twice(21) << "\n";
    std::cout << "  twice(string(\"ab\")) = " << twice(std::string("ab")) << "\n";

    std::cout << "\n=== 简写约束 ===\n";
    show(42);
    // show("x");   // ❌ 编译报错：字符串不是整数

    // ---------- 5. ranges：像接水管一样串起来，用到时才算 ----------
    std::cout << "\n=== ranges 管道 ===\n";
    std::vector<int> nums{1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    auto even_squares = nums
        | std::views::filter([](int x) { return x % 2 == 0; })   // 先筛出偶数
        | std::views::transform([](int x) { return x * x; });    // 再把每个偶数平方

    std::cout << "  偶数平方: ";
    for (int x : even_squares) std::cout << x << " ";
    std::cout << "\n";

    // 惰性求值：没人用到的地方就不算，所以只取前 3 个时后面的不用算
    // 先扔掉前 2 个，再取 3 个 → 就是第 3、4、5 个
    auto first3 = nums | std::views::drop(2) | std::views::take(3);
    std::cout << "  跳过 2 个再取 3 个: ";
    for (int x : first3) std::cout << x << " ";
    std::cout << "\n";

    // 反向视图：从后往前看，只取前 5 个（相当于最后 5 个）
    std::cout << "  反向: ";
    for (int x : nums | std::views::reverse | std::views::take(5)) std::cout << x << " ";
    std::cout << "\n";

    // ---------- 6. span：借来看一段连续内存，不复制也不拥有 ----------
    std::cout << "\n=== span ===\n";
    // 求和函数：不管传 vector 还是普通数组，只要内存连续都能接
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
