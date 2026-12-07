// ============================================================
// 01_function_template.cpp —— 函数模板、推导、特化、可变参数、if constexpr
// ============================================================
#include <iostream>
#include <string>
#include <vector>
#include <typeinfo>
#include <sstream>

// ---------- 1. 最基本的函数模板 ----------
template <typename T>
T my_max(T a, T b) { return a > b ? a : b; }

// ---------- 2. 两个类型参数 ----------
template <typename A, typename B>
auto my_add(A a, B b) { return a + b; }     // 返回类型用 auto 推导

// ---------- 3. 非类型模板参数：编译期常量 ----------
template <typename T, std::size_t N>
T array_sum(const T (&arr)[N])              // 数组引用，N 被推导出来，不会退化成指针
{
    T total{};
    for (std::size_t i = 0; i < N; ++i) total += arr[i];
    return total;
}

// ---------- 4. 用重载代替"函数模板偏特化"（语言不支持，只能这么做）----------
template <typename T>
std::string type_name(const T&) { return "普通类型"; }

template <typename T>
std::string type_name(T* const&) { return "指针类型"; }

// ---------- 5. 可变参数模板 + 折叠表达式（C++17）----------
template <typename... Args>
auto sum_all(Args... args) { return (args + ... + 0); }    // 一元右折叠，初始值 0

template <typename... Args>
void print_all(const Args&... args)
{
    std::cout << "  " << sizeof...(args) << " 个参数: ";
    ((std::cout << args << " "), ...);                      // 逗号折叠：依次执行
    std::cout << "\n";
}

// ---------- 6. if constexpr：编译期分支，不成立的分支不编译 ----------
template <typename T>
std::string describe(T v)
{
    if constexpr (std::is_integral_v<T>) {
        return "整数 " + std::to_string(v);
    } else if constexpr (std::is_floating_point_v<T>) {
        return "浮点 " + std::to_string(v);
    } else {
        std::ostringstream oss;
        oss << "其它 " << v;
        return oss.str();
    }
}

int main()
{
    std::cout << "=== 基本推导 ===\n";
    std::cout << "my_max(3, 7)       = " << my_max(3, 7) << "\n";
    std::cout << "my_max(2.5, 1.5)   = " << my_max(2.5, 1.5) << "\n";
    std::cout << "my_max(string)     = " << my_max(std::string("ab"), std::string("cd")) << "\n";
    // my_max(1, 2.5);   // ❌ 两个参数类型不同，推导失败

    std::cout << "\n=== 多类型参数 ===\n";
    std::cout << "my_add(1, 2.5) = " << my_add(1, 2.5) << "（返回 double）\n";

    std::cout << "\n=== 非类型模板参数 ===\n";
    int arr[] = {1, 2, 3, 4, 5};
    std::cout << "array_sum = " << array_sum(arr) << "，N 自动推导为 "
              << sizeof(arr) / sizeof(arr[0]) << "\n";

    std::cout << "\n=== 重载模拟偏特化 ===\n";
    int x = 1;
    std::cout << "  type_name(x)  = " << type_name(x) << "\n";
    std::cout << "  type_name(&x) = " << type_name(&x) << "\n";

    std::cout << "\n=== 可变参数模板 ===\n";
    std::cout << "sum_all(1,2,3,4)     = " << sum_all(1, 2, 3, 4) << "\n";
    std::cout << "sum_all(1.5,2.5)     = " << sum_all(1.5, 2.5) << "\n";
    print_all("字符串", 42, 3.14, 'c');

    std::cout << "\n=== if constexpr 编译期分派 ===\n";
    std::cout << "  " << describe(42) << "\n";
    std::cout << "  " << describe(3.14) << "\n";
    std::cout << "  " << describe(std::string("abc")) << "\n";

    std::cout << "\n模板是编译期展开的，运行时零开销；代价是编译慢、报错长\n";
    return 0;
}