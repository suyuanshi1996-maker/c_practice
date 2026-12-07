// ============================================================
// 04_operators.cpp —— 运算符：优先级、短路、位运算、浮点比较
// ============================================================
#include <iostream>
#include <cmath>
#include <iomanip>

int main()
{
    // ---------- 1. 优先级：不确定就加括号，可读性也是正确性 ----------
    int r = 2 + 3 * 4;      // 14，不是 20
    std::cout << "2 + 3 * 4 = " << r << "\n";

    // ---------- 2. 逻辑短路：&& 左边为假，右边根本不执行 ----------
    int x = 0;
    auto bad = [&] { x = 99; return true; };
    bool ok = (false && bad());     // bad() 不会跑
    std::cout << "短路后 x = " << x << "（保持 0 说明右边没执行）\n";

    // 利用短路做空指针保护：p && p->func() 是安全写法
    int* p = nullptr;
    if (p && *p > 0) std::cout << "不会进这里\n";
    else             std::cout << "空指针被短路挡住了\n";

    // ---------- 3. 位运算：权限、标志位、哈希里天天用 ----------
    unsigned flags = 0;
    constexpr unsigned kRead = 1u << 0;    // 0001
    constexpr unsigned kWrite = 1u << 1;   // 0010
    constexpr unsigned kExec = 1u << 2;    // 0100

    flags |= kRead | kWrite;                       // 置位
    std::cout << "\nflags = " << flags
              << " 可读? " << ((flags & kRead) != 0)
              << " 可执行? " << ((flags & kExec) != 0) << "\n";
    flags &= ~kWrite;                              // 清位
    std::cout << "清除写权限后 flags = " << flags << "\n";
    flags ^= kExec;                                // 翻转
    std::cout << "翻转执行权限后 flags = " << flags << "\n";

    // x << 1 等于乘 2，但对有符号数是未定义行为（溢出时），无符号才安全
    std::cout << "1 << 10 = " << (1u << 10) << "\n";

    // ---------- 4. 浮点数不能用 == 比较 ----------
    double a = 0.1 + 0.2;
    std::cout << std::setprecision(17) << "\n0.1+0.2 = " << a
              << "\n和 0.3 相等? " << (a == 0.3) << "  ← 二进制浮点存不下 0.1\n";
    double eps = 1e-9;
    std::cout << "用误差判断: " << (std::fabs(a - 0.3) < eps) << "\n";

    // ---------- 5. 自增：前置比后置快（后置要留一份旧值）----------
    int i = 5;
    int post = i++;     // post=5, i=6
    int pre = ++i;      // pre=7, i=7
    std::cout << "\npost=" << post << " pre=" << pre << " i=" << i << "\n";

    // ---------- 6. 三目运算符的类型陷阱 ----------
    // 两边类型不同时会发生隐式转换，下面这个表达式的结果类型是 double
    auto t = (1 > 0) ? 1 : 2.5;
    std::cout << "三目结果 = " << t << "（类型是 double）\n";
    return 0;
}