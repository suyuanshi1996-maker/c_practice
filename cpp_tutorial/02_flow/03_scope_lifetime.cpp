// ============================================================
// 03_scope_lifetime.cpp —— 作用域、生命周期、break/continue/return
// ============================================================
#include <iostream>
#include <string>

// 用一个会"喊话"的结构体，直观看到对象何时构造、何时析构
struct Noisy {
    std::string name;
    explicit Noisy(std::string n) : name(std::move(n)) { std::cout << "  + 构造 " << name << "\n"; }
    ~Noisy() { std::cout << "  - 析构 " << name << "\n"; }
};

int main()
{
    std::cout << "=== 1. 块作用域 ===\n";
    {
        Noisy a("块内对象A");
        std::cout << "  在块内使用 " << a.name << "\n";
    }   // 右花括号一到，a 立刻析构
    std::cout << "  已经出了块\n";

    std::cout << "\n=== 2. 循环体每次迭代都是一个新作用域 ===\n";
    for (int i = 1; i <= 2; ++i) {
        Noisy t("迭代" + std::to_string(i));
    }

    std::cout << "\n=== 3. 构造顺序是声明顺序，析构顺序正好相反 ===\n";
    {
        Noisy first("先声明");
        Noisy second("后声明");
    }

    std::cout << "\n=== 4. break / continue / return 的区别 ===\n";
    for (int i = 0; i < 10; ++i) {
        if (i % 2 == 0) continue;      // 跳过本次迭代剩余部分
        if (i > 7) break;              // 直接跳出整个循环
        std::cout << "  i=" << i << "\n";
    }

    // return 会结束整个函数，栈上所有对象（按逆序）析构
    auto early = [](int x) {
        Noisy local("early 内部");
        if (x < 0) { std::cout << "  x<0，提前 return\n"; return -1; }
        return x * 2;
    };
    std::cout << "  early(-1) = " << early(-1) << "\n";
    std::cout << "  early(5)  = " << early(5) << "\n";

    std::cout << "\n=== 5. static 局部变量：只构造一次，程序结束时析构 ===\n";
    for (int i = 0; i < 3; ++i) {
        static Noisy s("静态对象");
        std::cout << "  第 " << (i + 1) << " 次进来（不会重复构造）\n";
    }

    std::cout << "\n=== 6. 悬垂引用演示（只说原理，不真跑）===\n";
    std::cout << "  int& bad() { int x = 1; return x; }  // x 出函数就死了，引用悬空\n";

    std::cout << "\nmain 即将结束\n";
    return 0;
}