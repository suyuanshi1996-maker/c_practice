// ============================================================
// 02_variables.cpp —— 变量、类型、const、auto 和溢出的真实表现
// 自己编译运行：g++ -std=c++20 -Wall 02_variables.cpp -o a && ./a
// ============================================================
#include <iostream>
#include <limits>    // 用来查各种数字类型的最大值、最小值
#include <string>    // 字符串工具箱

int main()
{
    // ---------- 1. 各种数字类型的取值范围 ----------
    // numeric_limits<类型>::max() 能直接查出上限，编译时就定好了，绝对不会算错
    std::cout << "int 最大值     : " << std::numeric_limits<int>::max() << "\n";  // int 上限
    std::cout << "int 最小值     : " << std::numeric_limits<int>::min() << "\n";  // int 下限
    std::cout << "double 最大    : " << std::numeric_limits<double>::max() << "\n";  // double 上限

    // ---------- 2. 有符号整数装太满会「溢出」，结果是未定义的 ----------
    int big = std::numeric_limits<int>::max();   // 先拿到 int 能存的最大值
    // 在开了 -O2 优化的编译器眼里，下面这行可能被当成「根本不会发生」，连判断一起优化掉
    // 所以真实项目里要检查溢出，得用 __builtin_add_overflow 或者先转成更大的类型
    std::cout << "\n[危险演示] int 最大值 + 1 = " << (big + 1)
              << "  ← 未定义行为，别写这种代码\n";

    // ---------- 3. 无符号数减过头会「绕圈」，规则是定好的，但更容易踩坑 ----------
    unsigned int u = 0;                    // 无符号整数：不能存负数
    u -= 1;                                // 0 减 1 会绕回最大值 4294967295
    std::cout << "unsigned 0-1   : " << u << "\n";

    // ---------- 4. 整数除法会丢掉小数，混入小数才按小数算 ----------
    int a = 5, b = 2;                      // 两个整数
    std::cout << "\n5/2            = " << a / b << "   ← 整数除法直接舍掉小数\n";
    std::cout << "5.0/2          = " << 5.0 / b << " ← 有一个是浮点就按浮点算\n";

    // ---------- 5. const 和 constexpr：都是「不许改」，区别在什么时候定下来 ----------
    const double kPi = 3.1415926;      // 运行期常量：程序跑起来时才有值，也不能改
    constexpr int kMaxRetry = 3;       // 编译期常量：编译时就定死，能当数组长度、模板参数
    std::cout << "\nkPi=" << kPi << ", kMaxRetry=" << kMaxRetry << "\n";

    // ---------- 6. auto：让编译器自己猜类型，少写点字 ----------
    auto i = 42;                        // 整数，所以是 int
    auto d = 4.2;                       // 带小数点，所以是 double
    auto s = std::string{"hi"};         // 明确写成 std::string
    // 注意：auto 会把 const 和引用「脱掉」，想保留就写 auto& 或 const auto&
    const int ci = 7;                   // 只读的整数
    auto x1 = ci;                       // 变成普通 int（const 被丢掉了）
    auto& x2 = ci;                      // 变成 const int&（const 保住了）

    std::cout << "auto 推导：i=" << i << " d=" << d << " s=" << s
              << " x1=" << x1 << " x2=" << x2 << "\n";

    // ---------- 7. 类型转换：宁可用 static_cast 明着转，别让编译器偷偷转 ----------
    double dd = 3.99;                   // 带小数的数
    int cut = static_cast<int>(dd);     // 硬转成 int：小数直接砍掉 → 3，不是四舍五入
    std::cout << "\nstatic_cast<int>(3.99) = " << cut << "\n";

    return 0;
}
