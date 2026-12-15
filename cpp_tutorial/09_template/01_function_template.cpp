// ============================================================
// 01_function_template.cpp —— 函数模板：写一份代码，自动适配各种类型
// （顺带看类型推导、偏特化模拟、可变参数、if constexpr）
// ============================================================
#include <iostream>   // 输入输出工具箱，std::cout 在这里
#include <string>     // 字符串工具箱，std::string 在这里
#include <vector>     // 能自动变长的数组
#include <typeinfo>   // 查询类型信息的工具
#include <sstream>    // 字符串流，能把各种值拼成一段文字

// ---------- 1. 最基本的函数模板 ----------
// template <typename T> 的意思是：T 先当作「某个类型」占位，调用时再自动替换成实际类型
template <typename T>
T my_max(T a, T b) { return a > b ? a : b; }   // 谁大返回谁，类型 T 由调用时自动推导

// ---------- 2. 两个类型参数 ----------
template <typename A, typename B>
auto my_add(A a, B b) { return a + b; }   // 返回值类型用 auto 让编译器自己推

// ---------- 3. 非类型模板参数：把「编译时就知道的常量」当模板参数 ----------
template <typename T, std::size_t N>
T array_sum(const T (&arr)[N])              // 数组引用：N 自动推导出来，不会退化成指针
{
    T total{};   // 初始值 0（花括号初始化，int、double 都适用）
    for (std::size_t i = 0; i < N; ++i) total += arr[i];   // 把数组元素一个个加起来
    return total;
}

// ---------- 4. 用「重载」模拟偏特化（函数模板本身不支持偏特化，只能这么做）----------
template <typename T>
std::string type_name(const T&) { return "普通类型"; }   // 通用版本：谁都匹配

template <typename T>
std::string type_name(T* const&) { return "指针类型"; }   // 更专门的版本：指针优先选它

// ---------- 5. 可变参数模板 + 折叠表达式（C++17）：参数个数想写几个就写几个 ----------
template <typename... Args>
auto sum_all(Args... args) { return (args + ... + 0); }    // 把全部参数加起来，0 是初始值

template <typename... Args>
void print_all(const Args&... args)
{
    std::cout << "  " << sizeof...(args) << " 个参数: ";   // sizeof...(args)：参数一共有几个
    ((std::cout << args << " "), ...);                      // 逗号折叠：把所有参数依次打印出来
    std::cout << "\n";
}

// ---------- 6. if constexpr：编译期分支，不成立的分支根本不编译 ----------
// 普通 if 是两个分支都要能编译通过；if constexpr 在编译时就选好分支，另一个直接不要
template <typename T>
std::string describe(T v)
{
    if constexpr (std::is_integral_v<T>) {   // 编译期判断：T 是整数吗？
        return "整数 " + std::to_string(v);
    } else if constexpr (std::is_floating_point_v<T>) {   // 是小数类型吗？
        return "浮点 " + std::to_string(v);
    } else {   // 其它类型：用字符串流拼出文字
        std::ostringstream oss;
        oss << "其它 " << v;
        return oss.str();
    }
}

int main()
{
    std::cout << "=== 基本推导 ===\n";
    std::cout << "my_max(3, 7)       = " << my_max(3, 7) << "\n";   // T 推导成 int
    std::cout << "my_max(2.5, 1.5)   = " << my_max(2.5, 1.5) << "\n";   // T 推导成 double
    std::cout << "my_max(string)     = " << my_max(std::string("ab"), std::string("cd")) << "\n";
    // my_max(1, 2.5);   // ❌ 两个参数类型不同（int 和 double），T 推不出来，编译失败

    std::cout << "\n=== 多类型参数 ===\n";
    // int 和 double 相加，结果会自动变成 double
    std::cout << "my_add(1, 2.5) = " << my_add(1, 2.5) << "（返回 double）\n";

    std::cout << "\n=== 非类型模板参数 ===\n";
    int arr[] = {1, 2, 3, 4, 5};   // 普通数组，长度是 5
    std::cout << "array_sum = " << array_sum(arr) << "，N 自动推导为 "
              << sizeof(arr) / sizeof(arr[0]) << "\n";

    std::cout << "\n=== 重载模拟偏特化 ===\n";
    // x 是 int：匹配通用版本 type_name(const T&)
    int x = 1;
    std::cout << "  type_name(x)  = " << type_name(x) << "\n";
    // &x 是 int*：编译器会挑更专门的指针版本
    std::cout << "  type_name(&x) = " << type_name(&x) << "\n";

    std::cout << "\n=== 可变参数模板 ===\n";
    std::cout << "sum_all(1,2,3,4)     = " << sum_all(1, 2, 3, 4) << "\n";   // 4 个 int 全加起来
    std::cout << "sum_all(1.5,2.5)     = " << sum_all(1.5, 2.5) << "\n";   // 小数也能加起来
    print_all("字符串", 42, 3.14, 'c');   // 参数类型各不相同，依次打印

    std::cout << "\n=== if constexpr 编译期分派 ===\n";
    std::cout << "  " << describe(42) << "\n";   // T=int，走整数分支
    std::cout << "  " << describe(3.14) << "\n";   // T=double，走浮点分支
    std::cout << "  " << describe(std::string("abc")) << "\n";   // T=string，走 else 分支

    std::cout << "\n模板是编译期展开的，运行时零开销；代价是编译慢、报错长\n";
    return 0;
}
