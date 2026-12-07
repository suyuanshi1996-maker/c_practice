// ============================================================
// 01_basics.cpp —— 函数声明/定义、返回值、重载、默认参数
// ============================================================
#include <iostream>
#include <string>

// ---- 声明（原型）：告诉编译器"有这个函数"，定义可以放后面或别的文件 ----
int add(int a, int b);
double add(double a, double b);            // 重载：参数类型不同
std::string add(const std::string& a, const std::string& b);   // 再重载

void greet(std::string name, int times = 1);   // 默认参数写在声明里

// ---- 定义 ----
int add(int a, int b) { return a + b; }
double add(double a, double b) { return a + b; }
std::string add(const std::string& a, const std::string& b) { return a + b; }

void greet(std::string name, int times)        // 定义里不要再写 = 1
{
    for (int i = 0; i < times; ++i)
        std::cout << "  你好，" << name << "\n";
}

// ---- 返回多个值：用 pair / tuple / 结构体，别用"输出参数"的老写法 ----
#include <tuple>
std::tuple<int, int> divmod(int a, int b)
{
    return {a / b, a % b};        // C++17 起可以直接返回 {..}
}

// ---- 返回 void 也能提前 return ----
void check_positive(int x)
{
    if (x < 0) { std::cout << "  负数，直接返回\n"; return; }
    std::cout << "  正数 " << x << "\n";
}

int main()
{
    std::cout << "=== 重载 ===\n";
    std::cout << "add(1,2)          = " << add(1, 2) << "\n";
    std::cout << "add(1.5,2.5)      = " << add(1.5, 2.5) << "\n";
    std::cout << "add(\"ab\",\"cd\")   = " << add(std::string("ab"), std::string("cd")) << "\n";

    std::cout << "\n=== 默认参数 ===\n";
    greet("张三");          // 用默认 times=1
    greet("李四", 2);       // 覆盖默认值

    std::cout << "\n=== 返回多个值 ===\n";
    auto [q, r] = divmod(17, 5);
    std::cout << "17/5 = " << q << " 余 " << r << "\n";

    std::cout << "\n=== void 提前返回 ===\n";
    check_positive(-3);
    check_positive(7);

    // ---- 重载决议的一个坑：字面量 0 既能转 int 又能当空指针 ----
    // add(0, 0) 没问题；但如果有个接受 const char* 的重载，add(0,0) 就会歧义
    return 0;
}