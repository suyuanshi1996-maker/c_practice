// ============================================================
// 01_basics.cpp —— 函数的声明和定义、重载、默认参数、返回多个值
// ============================================================
#include <iostream>
#include <string>

// ---- 声明（也叫原型）：先跟编译器打个招呼「有这么一个函数」，
//      具体实现可以写在后面，或者写在别的文件里 ----
int add(int a, int b);   // 两个 int 相加
double add(double a, double b);   // 重载：函数名相同，但参数类型不同
std::string add(const std::string& a, const std::string& b);   // 再重载：拼字符串

void greet(std::string name, int times = 1);   // 默认参数写在声明里：不传就用 1

// ---- 定义：真正写清楚函数做什么 ----
int add(int a, int b) { return a + b; }   // 返回两个整数之和
double add(double a, double b) { return a + b; }   // 返回两个小数之和
// 把两段文字拼成一段
std::string add(const std::string& a, const std::string& b) { return a + b; }

void greet(std::string name, int times)        // 定义里不要再写 = 1
{
    for (int i = 0; i < times; ++i)
        std::cout << "  你好，" << name << "\n";
}

// ---- 想一次返回多个值：用 pair / tuple / 结构体，别用「输出参数」的老写法 ----
#include <tuple>
std::tuple<int, int> divmod(int a, int b)
{
    return {a / b, a % b};        // 返回商和余数；C++17 起可以直接返回 {..}
}

// ---- 返回 void（不返回值）的函数也能提前 return ----
void check_positive(int x)
{
    if (x < 0) { std::cout << "  负数，直接返回\n"; return; }   // 负数就打印一句然后提前结束
    std::cout << "  正数 " << x << "\n";
}

int main()
{
    std::cout << "=== 重载 ===\n";
    std::cout << "add(1,2)          = " << add(1, 2) << "\n";   // 调用 int 版
    std::cout << "add(1.5,2.5)      = " << add(1.5, 2.5) << "\n";   // 调用 double 版
    std::cout << "add(\"ab\",\"cd\")   = " << add(std::string("ab"), std::string("cd")) << "\n";

    std::cout << "\n=== 默认参数 ===\n";
    greet("张三");          // 没传次数，用默认值 times=1
    greet("李四", 2);       // 传了 2，把默认值覆盖掉

    std::cout << "\n=== 返回多个值 ===\n";
    auto [q, r] = divmod(17, 5);   // 把返回的两个值拆到 q（商）和 r（余数）里
    std::cout << "17/5 = " << q << " 余 " << r << "\n";

    std::cout << "\n=== void 提前返回 ===\n";
    check_positive(-3);
    check_positive(7);

    // ---- 重载选择的坑：字面量 0 既能当 int，也能当空指针 ----
    // add(0, 0) 没问题；但如果还有个接受 const char* 的重载，add(0,0) 就会不知道选哪个
    return 0;
}
