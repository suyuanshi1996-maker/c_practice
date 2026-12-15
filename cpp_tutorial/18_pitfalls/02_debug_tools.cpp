// ============================================================
// 02_debug_tools.cpp —— 故意制造可控的小错误，练习用工具找 bug
// 编译：g++ -std=c++20 -g -Wall -Wextra 02_debug_tools.cpp -o dbg
// 抓内存泄漏：valgrind --leak-check=full ./dbg
// ============================================================
#include <iostream>   // 屏幕输入输出
#include <vector>     // 可变长数组
#include <string>     // 字符串
#include <cassert>    // assert 断言宏

// ---------- 1. 一个故意忘记 delete 的函数（valgrind 能报出来） ----------
int* leak_on_purpose()
{
    int* p = new int[100];   // ⚠ 在堆上申请 100 个 int，故意不释放（这就是内存泄漏）
    p[0] = 1;
    return p;                // 把指针交回去，调用方如果忘了删就泄漏了
}

// ---------- 2. 用 RAII 修好的版本 ----------
// RAII：把资源交给对象管，对象销毁时自动释放，不用你手动 delete
std::vector<int> no_leak()
{
    std::vector<int> v(100, 1);   // 对象放在栈上，离开函数时自动销毁、自动释放内存
    return v;
}

// ---------- 3. 断言：把「我以为」变成运行时的检查 ----------
int checked_divide(int a, int b)
{
    // 断言：b 为 0 时立刻中止程序并报错（括号里的文字就是报错提示）
    assert(b != 0 && "调用 checked_divide 时除数不能为 0");
    return a / b;
}

// ---------- 4. 边界检查：at() vs [] ----------
void boundary_demo()
{
    std::vector<int> v{1, 2, 3};
    std::cout << "  v.at(1) = " << v.at(1) << "（越界会抛 out_of_range）\n";
    try {   // try 包住可能出错的代码
        std::cout << "  v.at(99) = " << v.at(99) << "\n";
    } catch (const std::out_of_range& e) {   // 越界时 at() 会抛出异常，这里接住
        std::cout << "  at(99) 抛异常: " << e.what() << "\n";
    }
    std::cout << "  而 v[99] 是 UB，不检查、不报错、直接读脏内存\n";
}

int main()
{
    std::cout << "=== 故意泄漏（用 valgrind 检查）===\n";
    int* leaked = leak_on_purpose();   // 拿到申请的内存
    std::cout << "  拿到指针 " << static_cast<const void*>(leaked) << " 但没有释放\n";
    std::cout << "  valgrind 会报: definitely lost: 400 bytes in 1 blocks\n";
    // 为了教学，这里最后手动释放一下（生产代码不该这样）
    delete[] leaked;   // 手动释放 new[] 申请的内存

    std::cout << "\n=== RAII 版本 ===\n";
    auto v = no_leak();   // 拿到 vector，里面已经装好 100 个 1
    std::cout << "  vector 大小 " << v.size() << "，无需手动释放\n";

    std::cout << "\n=== 断言 ===\n";
    std::cout << "  checked_divide(10, 2) = " << checked_divide(10, 2) << "\n";
    std::cout << "  checked_divide(10, 0) 会触发 assert 中止（这里不调用）\n";
#ifdef NDEBUG   // NDEBUG 是 Release 构建时自动定义的宏
    std::cout << "  当前是 Release（定义了 NDEBUG），assert 被编译掉\n";
#else
    std::cout << "  当前是 Debug，assert 生效\n";
#endif

    std::cout << "\n=== 边界检查 ===\n";
    boundary_demo();

    std::cout << "\n=== 调试工作流 ===\n"
              << "  1) 先 -Wall -Wextra 编译，警告全修\n"
              << "  2) gdb 断点：gdb ./dbg，break main，run，bt 看栈\n"
              << "  3) 内存问题：-fsanitize=address 或 valgrind\n"
              << "  4) 性能问题：perf record / gprof，不要靠猜\n"
              << "  5) 关键不变量用 assert 写下来，比注释管用\n";
    return 0;
}
