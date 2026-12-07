// ============================================================
// 02_debug_tools.cpp —— 故意制造可控的错误场景，练习用工具定位
// 编译：g++ -std=c++20 -g -Wall -Wextra 02_debug_tools.cpp -o dbg
// 抓泄漏：valgrind --leak-check=full ./dbg
// ============================================================
#include <iostream>
#include <vector>
#include <string>
#include <cassert>

// ---------- 1. 一个忘记 delete 的函数（valgrind 能报出来）----------
int* leak_on_purpose()
{
    int* p = new int[100];          // ⚠ 故意泄漏
    p[0] = 1;
    return p;                        // 调用方忘了接住并释放
}

// ---------- 2. 一个用 RAII 修的版本 ----------
std::vector<int> no_leak()
{
    std::vector<int> v(100, 1);      // 栈对象，析构自动释放
    return v;
}

// ---------- 3. 断言：把"我以为"变成"编译/运行期检查" ----------
int checked_divide(int a, int b)
{
    assert(b != 0 && "调用 checked_divide 时除数不能为 0");
    return a / b;
}

// ---------- 4. 边界检查：at() vs [] ----------
void boundary_demo()
{
    std::vector<int> v{1, 2, 3};
    std::cout << "  v.at(1) = " << v.at(1) << "（越界会抛 out_of_range）\n";
    try {
        std::cout << "  v.at(99) = " << v.at(99) << "\n";
    } catch (const std::out_of_range& e) {
        std::cout << "  at(99) 抛异常: " << e.what() << "\n";
    }
    std::cout << "  而 v[99] 是 UB，不检查、不报错、直接读脏内存\n";
}

int main()
{
    std::cout << "=== 故意泄漏（用 valgrind 检查）===\n";
    int* leaked = leak_on_purpose();
    std::cout << "  拿到指针 " << static_cast<const void*>(leaked) << " 但没有释放\n";
    std::cout << "  valgrind 会报: definitely lost: 400 bytes in 1 blocks\n";
    // 为了教学，这里最后手动释放一下（生产代码不该这样）
    delete[] leaked;

    std::cout << "\n=== RAII 版本 ===\n";
    auto v = no_leak();
    std::cout << "  vector 大小 " << v.size() << "，无需手动释放\n";

    std::cout << "\n=== 断言 ===\n";
    std::cout << "  checked_divide(10, 2) = " << checked_divide(10, 2) << "\n";
    std::cout << "  checked_divide(10, 0) 会触发 assert 中止（这里不调用）\n";
#ifdef NDEBUG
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