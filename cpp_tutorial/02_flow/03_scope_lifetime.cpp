// ============================================================
// 03_scope_lifetime.cpp —— 作用域、对象的生与死、break/continue/return
// ============================================================
#include <iostream>
#include <string>

// 用一个会「喊话」的结构体，直观看到对象什么时候被创建、什么时候被销毁
struct Noisy {
    std::string name;   // 对象的名字，方便打印时分辨是谁
    // 每次创建对象就会打印一行，方便观察
    explicit Noisy(std::string n) : name(std::move(n)) { std::cout << "  + 构造 " << name << "\n"; }
    ~Noisy() { std::cout << "  - 析构 " << name << "\n"; }   // 对象销毁时自动调用
};

int main()
{
    std::cout << "=== 1. 块作用域 ===\n";
    {
        Noisy a("块内对象A");   // 进入这个花括号块，a 被创建
        std::cout << "  在块内使用 " << a.name << "\n";
    }   // 右花括号一到，a 立刻被销毁
    std::cout << "  已经出了块\n";

    std::cout << "\n=== 2. 循环体每次迭代都是一个新作用域 ===\n";
    for (int i = 1; i <= 2; ++i) {
        Noisy t("迭代" + std::to_string(i));   // 每转一圈都新建一个，转完就销毁
    }

    std::cout << "\n=== 3. 构造顺序是声明顺序，析构顺序正好相反 ===\n";
    {
        Noisy first("先声明");    // 先创建 first
        Noisy second("后声明");   // 再创建 second
    }   // 销毁时反过来：先 second，再 first

    std::cout << "\n=== 4. break / continue / return 的区别 ===\n";
    for (int i = 0; i < 10; ++i) {
        if (i % 2 == 0) continue;      // 偶数就跳过这次剩下的代码，直接下一轮
        if (i > 7) break;              // 超过 7 就直接结束整个循环
        std::cout << "  i=" << i << "\n";
    }

    // return 会结束整个函数，函数里的对象会按相反顺序全部销毁
    auto early = [](int x) {           // 定义一个匿名小函数
        Noisy local("early 内部");     // 函数一进来就创建
        // 提前 return 也会正常销毁 local
        if (x < 0) { std::cout << "  x<0，提前 return\n"; return -1; }
        return x * 2;                  // 正常返回两倍
    };
    std::cout << "  early(-1) = " << early(-1) << "\n";
    std::cout << "  early(5)  = " << early(5) << "\n";

    std::cout << "\n=== 5. static 局部变量：只构造一次，程序结束时析构 ===\n";
    for (int i = 0; i < 3; ++i) {
        static Noisy s("静态对象");    // 第一次进来才创建，之后一直留着复用
        std::cout << "  第 " << (i + 1) << " 次进来（不会重复构造）\n";
    }

    std::cout << "\n=== 6. 悬垂引用演示（只说原理，不真跑）===\n";
    std::cout << "  int& bad() { int x = 1; return x; }  // x 出函数就死了，引用悬空\n";

    std::cout << "\nmain 即将结束\n";
    return 0;
}
