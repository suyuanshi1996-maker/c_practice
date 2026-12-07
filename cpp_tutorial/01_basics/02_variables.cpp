// ============================================================
// 02_variables.cpp —— 变量、类型、const、auto、溢出的真实表现
// 编译：g++ -std=c++20 -Wall 02_variables.cpp -o a && ./a
// ============================================================
#include <iostream>
#include <limits>    // std::numeric_limits，用来查类型的边界
#include <string>

int main()
{
    // ---------- 1. 基本类型与边界 ----------
    // numeric_limits<T>::max() 是编译期常量，绝对不会猜错
    std::cout << "int 最大值     : " << std::numeric_limits<int>::max() << "\n";
    std::cout << "int 最小值     : " << std::numeric_limits<int>::min() << "\n";
    std::cout << "double 最大    : " << std::numeric_limits<double>::max() << "\n";

    // ---------- 2. 有符号溢出是未定义行为 ----------
    int big = std::numeric_limits<int>::max();
    // 下面这行在开了 -O2 的编译器眼里可能是"永远不会发生"，直接优化掉判断
    // 所以真实项目里判断溢出要用 __builtin_add_overflow 或先转成更大的类型
    std::cout << "\n[危险演示] int 最大值 + 1 = " << (big + 1)
              << "  ← 未定义行为，别写这种代码\n";

    // ---------- 3. 无符号回绕是"定义了的"，但更容易埋雷 ----------
    unsigned int u = 0;
    u -= 1;                                   // 变成 4294967295
    std::cout << "unsigned 0-1   : " << u << "\n";

    // ---------- 4. 整数除法与浮点 ----------
    int a = 5, b = 2;
    std::cout << "\n5/2            = " << a / b << "   ← 整数除法直接舍掉小数\n";
    std::cout << "5.0/2          = " << 5.0 / b << " ← 有一个是浮点就按浮点算\n";

    // ---------- 5. const 与 constexpr ----------
    const double kPi = 3.1415926;      // 运行期常量：只读，但值可以在运行时决定
    constexpr int kMaxRetry = 3;       // 编译期常量：能当数组长度、模板参数
    std::cout << "\nkPi=" << kPi << ", kMaxRetry=" << kMaxRetry << "\n";

    // ---------- 6. auto：让编译器替你写类型 ----------
    auto i = 42;                        // int
    auto d = 4.2;                       // double（字面量带小数点就是 double）
    auto s = std::string{"hi"};         // std::string
    // auto 会丢掉顶层 const 和引用，需要保留时写 auto& / const auto&
    const int ci = 7;
    auto x1 = ci;                       // int（const 被丢了）
    auto& x2 = ci;                      // const int&（保留）

    std::cout << "auto 推导：i=" << i << " d=" << d << " s=" << s
              << " x1=" << x1 << " x2=" << x2 << "\n";

    // ---------- 7. 类型转换：显式优于隐式 ----------
    double dd = 3.99;
    int cut = static_cast<int>(dd);     // 截断，不是四舍五入 → 3
    std::cout << "\nstatic_cast<int>(3.99) = " << cut << "\n";

    return 0;
}